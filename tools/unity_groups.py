import os
import re
import sys
from pathlib import Path

KEYWORDS = set("""alignas alignof asm auto bool break case catch char char8_t char16_t char32_t class concept const consteval
constexpr constinit const_cast continue co_await co_return co_yield decltype default delete do double dynamic_cast else
enum explicit export extern false float for friend goto if inline int long mutable namespace new noexcept nullptr operator
private protected public register reinterpret_cast requires return short signed sizeof static static_assert static_cast
struct switch template this thread_local throw true try typedef typeid typename union unsigned using virtual void volatile
wchar_t while final override __declspec __forceinline""".split())

TOKEN = re.compile(
    r'(?:u8|u|U|L)?R"([^(\s"]*)\(.*?\)\1"'
    r'|(?:u8|u|U|L)?"(?:\\.|[^"\\\n])*"'
    r"|(?:u8|u|U|L)?'(?:\\.|[^'\\\n])*'"
    r'|//[^\n]*|/\*.*?\*/'
    r'|^[ \t]*#(?:\\\n|[^\n])*'
    r'|[A-Za-z_]\w*|\d[\w.\']*|::|->|\S',
    re.S | re.M)
DECL_BEFORE = set("""void int float double bool char auto long short unsigned signed const constexpr consteval static inline
virtual explicit struct class enum union typename operator > * & && ~""".split())
IDENT = re.compile(r'[A-Za-z_]\w*$')
GROUP_MAX = 8


def is_ident(t):
    return bool(IDENT.match(t)) and t not in KEYWORDS


class Unit:
    def __init__(self, origin):
        self.origin = origin
        self.names = {}
        self.funcs = set()
        self.ext_defs = {}
        self.nsfuncs = set()
        self.calls = set()
        self.tokens = set()
        self.macros = set()
        self.using_ns = set()
        self.includes = []
        self.alone = None

    def add(self, name, origin, prefix=''):
        self.names.setdefault(prefix + name, set()).add(origin)


def skip_angles(s, i):
    depth = 0
    while i < len(s):
        if s[i] == '<':
            depth += 1
        elif s[i] == '>':
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    return i


def strip_prefix(s):
    i = 0
    while i < len(s):
        if s[i] == 'template' and i + 1 < len(s) and s[i + 1] == '<':
            i = skip_angles(s, i + 1)
        elif s[i] == '[' and i + 1 < len(s) and s[i + 1] == '[':
            j = i + 2
            while j + 1 < len(s) and not (s[j] == ']' and s[j + 1] == ']'):
                j += 1
            i = j + 2
        else:
            break
    return s[i:]


def unqualified(s, k):
    return k == 0 or s[k - 1] not in ('::', '.', '->')


def declared(u, s, anon, body, header, ns):
    s = strip_prefix(s)
    if not s:
        return
    own = u.origin
    if s[0] == 'using':
        if len(s) > 1 and s[1] == 'namespace':
            u.using_ns.add(''.join(t for t in s[2:] if t != ';'))
        elif len(s) > 2 and s[2] == '=':
            u.add(s[1], 'same:' + ''.join(t for t in s[3:] if t not in (';', 'typename')).lstrip(':'), ns)
        else:
            idents = [t for t in s[1:] if is_ident(t)]
            if idents:
                u.add(idents[-1], 'same:' + ''.join(t for t in s[1:] if t not in (';', 'typename')).lstrip(':'), ns)
        return
    if s[0] == 'namespace':
        if len(s) > 1:
            u.add(s[1], own, ns)
        return
    if s[0] == 'static_assert':
        return
    if s[0] == 'typedef':
        for k, t in enumerate(s):
            if is_ident(t) and (k + 1 == len(s) or s[k + 1] in (';', ')', '[', ',')):
                u.add(t, own, ns)
        return
    heads = [k for k, t in enumerate(s) if t in ('struct', 'class', 'union', 'enum')]
    if heads and '(' not in s[:heads[0]] and '=' not in s[:heads[0]]:
        k = heads[0] + 1
        while k < len(s) and s[k] in ('class', 'struct', '__declspec'):
            k += 1
        if k < len(s) and is_ident(s[k]):
            fwd = k + 1 == len(s) or s[k + 1] == ';'
            u.add(s[k], own if anon or (not header and not fwd) else 'type:' + ns + s[k], ns)
        if '{}' not in s:
            return
        s = s[s.index('{}') + 1:]
    stop = s.index('(') if '(' in s else len(s)
    private = anon or 'static' in s[:stop]
    internal_var = private or (not header and ('const' in s[:stop] or 'constexpr' in s[:stop]) and 'extern' not in s[:stop])
    depth = 0
    angle = 0
    seen_eq = False
    found_fn = False
    for k, t in enumerate(s):
        if t in ('(', '['):
            if t == '(' and depth == 0 and not seen_eq and not found_fn and k > 0:
                op = [j for j in range(max(0, k - 4), k) if s[j] == 'operator']
                name = 'operator' + ''.join(s[op[0] + 1:k]) if op else s[k - 1]
                at = op[0] if op else k - 1
                if (op or is_ident(name)) and unqualified(s, at) and name not in ('decltype', 'alignas', '__declspec'):
                    found_fn = True
                    if ns:
                        u.nsfuncs.add((ns, name))
                    else:
                        u.funcs.add(name)
                    if private or (not header and '=' in s[k:]):
                        u.add(name, own, ns)
                    else:
                        u.add(name, 'ext:' + ns + name, ns)
                        if body:
                            u.ext_defs[ns + name] = u.ext_defs.get(ns + name, 0) + 1
                elif op or is_ident(name):
                    found_fn = True
            elif t == '[' and depth == 0 and angle == 0 and k > 0 and is_ident(s[k - 1]) and unqualified(s, k - 1):
                u.add(s[k - 1], own if internal_var else 'ext:' + ns + s[k - 1], ns)
            depth += 1
        elif t in (')', ']'):
            depth -= 1
        elif depth == 0 and not seen_eq and not found_fn and t == '<' and k > 0:
            angle += 1
        elif depth == 0 and angle > 0 and t == '>':
            angle -= 1
        elif depth == 0 and angle == 0 and t in ('=', ',', '{}', ';'):
            if k > 0 and is_ident(s[k - 1]) and unqualified(s, k - 1) and not (found_fn and t != '=' and s[k - 1] in ('const', 'override')):
                u.add(s[k - 1], own if internal_var or found_fn else 'ext:' + ns + s[k - 1], ns)
            if t == '=':
                seen_eq = True
            if t == ',':
                seen_eq = False


def flat(s):
    out, depth = [], 0
    for t in s:
        if t in ('(', '['):
            if depth == 0:
                out.append(t)
            depth += 1
        elif t in (')', ']'):
            depth -= 1
        elif depth == 0:
            out.append(t)
    return out


def nsp(stack):
    named = [n for n in stack if n]
    return '::'.join(named) + '::' if named else ''


def scan(path):
    text = path.read_text(encoding='utf-8', errors='replace')
    header = path.suffix.lower() != '.cpp'
    u = Unit(str(path))
    code = []
    for m in TOKEN.finditer(text):
        t = m.group(0)
        c = t[0]
        if c == '/' and len(t) > 1 and t[1] in '/*':
            continue
        if c in ' \t#':
            d = re.match(r'\s*#\s*(\w+)\s*(.*)', t.replace('\\\n', ' '), re.S)
            if not d:
                continue
            kind, rest = d.group(1), d.group(2)
            if kind == 'define':
                name = re.match(r'\w+', rest)
                if name:
                    u.macros.add(name.group(0))
                    if name.group(0).endswith('_IMPLEMENTATION'):
                        u.alone = 'defines ' + name.group(0)
            elif kind == 'undef':
                u.macros.discard(rest.strip())
            elif kind == 'include':
                inc = re.match(r'"([^"]+)"', rest)
                if inc:
                    u.includes.append(inc.group(1))
            continue
        if t[-1] in '"\'' and len(t) > 1:
            t = '"'
        code.append(t)
    n = len(code)
    for k, t in enumerate(code):
        if is_ident(t) and unqualified(code, k):
            u.tokens.add(t)
            if k + 1 < n and code[k + 1] in ('(', '<'):
                prev = code[k - 1] if k else ''
                if not (is_ident(prev) or prev in DECL_BEFORE):
                    u.calls.add(t)
    kinds = []
    anon = []
    inner = 0
    stmt = []
    enum_body = None
    for t in code:
        if inner == 0:
            if t == '{':
                s = strip_prefix(stmt)
                if s and (s[0] == 'namespace' or (s[0] == 'inline' and len(s) > 1 and s[1] == 'namespace')):
                    anon.append('' if not is_ident(s[-1]) else s[-1])
                    stmt = []
                elif s and s[0] == 'extern' and len(s) == 2 and s[1] == '"':
                    anon.append(None)
                    stmt = []
                else:
                    heads = [k for k, x in enumerate(s) if x in ('struct', 'class', 'union', 'enum')]
                    if heads and '(' not in s[:heads[0]] and '=' not in s[:heads[0]]:
                        h = heads[0]
                        enum_body = [] if s[h] == 'enum' and (len(s) <= h + 1 or s[h + 1] not in ('class', 'struct')) else None
                        kinds.append('class')
                    elif '=' in flat(s) or '(' not in s:
                        kinds.append('init')
                    else:
                        declared(u, stmt, '' in anon, True, header, nsp(anon))
                        stmt = []
                        kinds.append('fn')
                    inner = 1
            elif t == '}':
                if anon:
                    anon.pop()
                stmt = []
            elif t == ';':
                stmt.append(t)
                declared(u, stmt, '' in anon, False, header, nsp(anon))
                stmt = []
            else:
                stmt.append(t)
        else:
            if t == '{':
                inner += 1
            elif t == '}':
                inner -= 1
            if enum_body is not None:
                if inner == 0:
                    for k, x in enumerate(enum_body):
                        if is_ident(x) and (k == 0 or enum_body[k - 1] == ','):
                            u.add(x, u.origin)
                    enum_body = None
                elif inner == 1:
                    enum_body.append(t)
            if inner == 0:
                if kinds.pop() == 'fn':
                    stmt = []
                else:
                    stmt.append('{}')
    return u


def main():
    engine = Path(sys.argv[1]).resolve()
    sources = [l.strip() for l in Path(sys.argv[2]).read_text().splitlines() if l.strip()]
    out = Path(sys.argv[3])
    if os.environ.get('ORE_UNITY_FAIL'):
        print('ORE_UNITY_FAIL is set', file=sys.stderr)
        return 2
    roots = [engine / 'game', engine / 'core']
    units = {}
    resolved = {}

    def unit(p):
        if p not in units:
            units[p] = scan(p)
        return units[p]

    def resolve(inc, base):
        key = (inc, base)
        if key not in resolved:
            resolved[key] = None
            for d in [base] + roots:
                p = d / inc
                if p.is_file():
                    resolved[key] = Path(os.path.normpath(p))
                    break
        return resolved[key]

    def closure(p):
        seen, todo = set(), [p]
        while todo:
            q = todo.pop()
            if q in seen:
                continue
            seen.add(q)
            for inc in unit(q).includes:
                r = resolve(inc, q.parent)
                if r and r not in seen:
                    todo.append(r)
        return seen

    cpps = []
    for s in sources:
        p = Path(s) if os.path.isabs(s) else engine / s
        p = Path(os.path.normpath(p))
        if p.suffix.lower() == '.cpp' and p not in cpps:
            cpps.append(p)
    closures = {p: closure(p) for p in cpps}
    definers = {}
    for p, c in closures.items():
        for q in c:
            for n, count in units[q].ext_defs.items():
                definers.setdefault(n, set()).add(q)
                if count > 1 and q.suffix.lower() == '.cpp':
                    definers[n].add(None)
    multi = {n for n, d in definers.items() if len(d) > 1}

    files = []
    for p in cpps:
        names, funcs, nsfuncs, macros, tokens, calls = {}, set(), set(), set(), set(), set()
        for q in closures[p]:
            v = units[q]
            for n, o in v.names.items():
                names.setdefault(n, set()).update(o)
            funcs |= v.funcs
            nsfuncs |= v.nsfuncs
            macros |= v.macros
            tokens |= v.tokens
            calls |= v.calls
        own = units[p]
        for n, o in own.names.items():
            if 'ext:' + n in names[n] and n not in own.funcs and n.rsplit('::', 1)[-1] not in {f for _, f in own.nsfuncs}:
                names[n].discard(own.origin)
        for n in multi & names.keys():
            names[n] = {'multi:' + str(p)}
        alone = units[p].alone
        if p.name == 'main.cpp':
            alone = 'entry point'
        files.append(dict(path=p, names={n: frozenset(o) for n, o in names.items()}, funcs=funcs, nsfuncs=nsfuncs, macros=macros,
                          tokens=tokens, calls=calls, key=frozenset(units[p].using_ns), alone=alone))

    def clash(a, b):
        an, bn = a['names'], b['names']
        for n in an.keys() & bn.keys():
            if an[n] != bn[n]:
                return 'name ' + n
        for x, y in ((a, b), (b, a)):
            m = (x['macros'] - y['macros']) & y['tokens']
            if m:
                return 'macro ' + min(m)
            c = (x['funcs'] - y['names'].keys()) & y['calls']
            if c:
                return 'call ' + min(c)
            for ns, f in x['nsfuncs']:
                if f in y['calls'] and ns + f not in y['names'] and any(p in y['tokens'] for p in ns.split('::') if p):
                    return 'call ' + ns + f
        return None

    pool = [f for f in files if not f['alone']]
    for f in pool:
        f['degree'] = sum(1 for o in pool if o is not f and (o['key'] != f['key'] or clash(f, o)))
    pool.sort(key=lambda f: (-f['degree'], str(f['path'])))
    groups = []
    for f in pool:
        for g in groups:
            if len(g) < GROUP_MAX and g[0]['key'] == f['key'] and not any(clash(f, o) for o in g):
                g.append(f)
                break
        else:
            groups.append([f])
    lines = []
    batched = batches = 0
    for k, g in enumerate(groups):
        if len(g) < 2:
            continue
        batches += 1
        batched += len(g)
        for f in g:
            lines.append('set_source_files_properties("%s" PROPERTIES UNITY_GROUP ore_batch_%d)' % (f['path'].as_posix(), k))
    summary = '%d files in %d batches, %d files compiled alone' % (batched, batches, len(files) - batched)
    lines.append('set(ORE_UNITY_SUMMARY "%s")' % summary)
    out.write_text('\n'.join(lines) + '\n')
    if '--list' in sys.argv:
        for g in groups:
            print(len(g), ' '.join(f['path'].name for f in g))
            if len(g) == 1:
                f = g[0]
                why = {}
                for o in files:
                    if o is not f and not o['alone']:
                        r = clash(f, o) if o['key'] == f['key'] else 'using ' + ','.join(sorted(o['key']))
                        why[r] = why.get(r, 0) + 1
                print('   ', sorted(why.items(), key=lambda x: -x[1])[:6])
        for f in files:
            if f['alone']:
                print('alone:', f['path'].name, f['alone'])
    print(summary)
    return 0


if __name__ == '__main__':
    sys.exit(main())
