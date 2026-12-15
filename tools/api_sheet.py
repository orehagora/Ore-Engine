#!/usr/bin/env python3
"""Write engine/judging/API_SHEET.md: one API sheet for engine/game/*.h and engine/core/*.h.

Per header: its path, the one-line comment at the top, then every struct/class/namespace name and every
public function declaration, one line each. Bodies, private/protected sections and member variables are left out.
Standard library only. Run: python tools/api_sheet.py
"""
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "engine" / "judging" / "API_SHEET.md"
LINE_BUDGET = 900
TRIVIAL_BODY = 60  # chars; an inline body this short with at most one statement is a trivial getter or setter

COMMENT_OR_LITERAL = re.compile(
    r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
PREPROC = re.compile(r'^[ \t]*#[^\n]*', re.M)
# constructor initializer lists: ") : a(x), b{y} {" becomes ") {" so their braces do not look like bodies
INIT_LIST = re.compile(r'(\))\s*:\s*(?:\w+\s*(?:\([^()]*\)|\{[^{}]*\})\s*,?\s*)+(?=\{)')
TAIL_FN = re.compile(r'\)\s*(?:const|noexcept|override|final|volatile|&&?|=\s*(?:0|default|delete)|\s)*$')
TEMPLATE_PREFIX = re.compile(r'^template\s*<.*?>\s*')
SKIP_DECL = re.compile(r'(using|typedef|friend|static_assert|enum)\b')
FWD_DECL = re.compile(r'^(struct|class|union)\s+\w+$')
TYPE_HEAD = re.compile(r'(struct|class|union)\s+(\w+)')
NS_HEAD = re.compile(r'namespace\b\s*([\w:]*)')


def norm(s):
    return re.sub(r'\s+', ' ', s).strip()


def strip_tpl(s):
    return TEMPLATE_PREFIX.sub('', s)


def top_comment(raw):
    for line in raw.splitlines():
        t = line.strip()
        if not t or t.startswith('#'):
            continue
        return t[2:].strip() if t.startswith('//') else None
    return None


def parse(raw, drop_trivial):
    """Return [(depth, text)] for one header."""
    text = COMMENT_OR_LITERAL.sub(
        lambda m: ' ' if m.group(0)[0] == '/' else ('""' if m.group(0)[0] == '"' else "''"), raw)
    text = PREPROC.sub('', text)
    text = INIT_LIST.sub(r'\1', text)

    out = []
    stack = [dict(kind='namespace', named=False, show=True, access='public')]

    def depth():
        return sum(1 for e in stack if e.get('named'))

    def visible_in(parent):
        return parent['show'] and (parent['kind'] == 'namespace' or parent['access'] == 'public')

    def finish(entry, end):
        if entry['kind'] != 'body' or not entry.get('sig'):
            return
        body = norm(text[entry['start'] + 1:end])
        trivial = len(body) <= TRIVIAL_BODY and body.count(';') <= 1
        if not (drop_trivial and trivial):
            out.append((entry['depth'], entry['sig']))

    def declare(s, top):
        if not s or SKIP_DECL.match(s) or FWD_DECL.match(s):
            return
        if '(' not in s or not TAIL_FN.search(s) or '=' in s.split('(')[0] or re.search(r'\(\s*\*', s):
            return
        out.append((depth(), s))

    buf = []
    i, n = 0, len(text)
    while i < n:
        ch = text[i]
        top = stack[-1]
        if ch == ':' and (i + 1 >= n or text[i + 1] != ':') and (i == 0 or text[i - 1] != ':'):
            label = ''.join(buf).strip()
            if top['kind'] == 'class' and label in ('public', 'private', 'protected'):
                top['access'] = label
                buf = []
                i += 1
                continue
        if ch == ';':
            s = strip_tpl(norm(''.join(buf)))
            buf = []
            if top['kind'] in ('namespace', 'class') and top['show'] and (
                    top['kind'] == 'namespace' or top['access'] == 'public'):
                declare(s, top)
        elif ch == '{':
            s = strip_tpl(norm(''.join(buf)))
            buf = []
            if top['kind'] in ('namespace', 'class'):
                m_ns = NS_HEAD.match(s) if not '(' in s else None
                m_ty = TYPE_HEAD.match(s) if not m_ns and '=' not in s and '(' not in s else None
                if m_ns:
                    name = m_ns.group(1)
                    show = top['show']
                    stack.append(dict(kind='namespace', named=bool(name), show=show, access='public'))
                    if name and show:
                        out.append((depth() - 1, 'namespace ' + name))
                elif m_ty:
                    kind = m_ty.group(1)
                    show = visible_in(top)
                    if show:
                        out.append((depth(), s))
                    default = 'private' if kind == 'class' else 'public'
                    stack.append(dict(kind='class', named=show, show=show, access=default))
                elif '(' in s and TAIL_FN.search(s) and not re.search(r'\(\s*\*', s):
                    show = visible_in(top)
                    stack.append(dict(kind='body', named=False, show=False, access='public',
                                      sig=s if show else None, depth=depth(), start=i))
                    stack[-1]['show'] = show
                else:
                    stack.append(dict(kind='other', named=False, show=False, access='public'))
            else:
                stack.append(dict(kind='other', named=False, show=False, access='public'))
        elif ch == '}':
            buf = []
            if len(stack) > 1:
                finish(stack.pop(), i)
        else:
            buf.append(ch)
        i += 1
    return out


def build(files, drop_trivial):
    lines = ['# Engine API sheet', '',
             'Generated by `tools/api_sheet.py` from `engine/game/*.h` and `engine/core/*.h`. '
             'Type names and public function declarations only: bodies, private sections and member variables are left out.',
             '']
    headers = 0
    for f in files:
        headers += 1
        rel = f.relative_to(ROOT).as_posix()
        raw = f.read_text(encoding='utf-8', errors='replace')
        lines += ['## ' + rel, '']
        c = top_comment(raw)
        if c:
            lines += ['> ' + c, '']
        for d, t in parse(raw, drop_trivial):
            lines.append('  ' * d + '- `' + t + '`')
        lines.append('')
    return '\n'.join(lines).rstrip('\n') + '\n', headers


def main():
    files = sorted((ROOT / 'engine' / 'game').glob('*.h')) + sorted((ROOT / 'engine' / 'core').glob('*.h'))
    text, headers = build(files, drop_trivial=False)
    if text.count('\n') > LINE_BUDGET:
        text, headers = build(files, drop_trivial=True)
    with open(OUT, 'w', encoding='utf-8', newline='\n') as fh:
        fh.write(text)
    print(f'{OUT}: {text.count(chr(10))} lines, {headers} headers')


if __name__ == '__main__':
    main()
