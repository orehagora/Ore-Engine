"""Validate the authored campaign graph and its mandatory screen budget."""
from collections import Counter, defaultdict, deque
from itertools import permutations
from pathlib import Path
import json


PLAN = Path(__file__).resolve().parents[1] / "hollow_knight_production_plan.json"
EXPECTED = (30, 45, 80, 80, 100, 85, 100, 110, 80, 110, 110, 125, 110, 115, 120, 170, 50)
COMMISSIONING = ("upper_ready", "low_ready", "loom_ready")


def verify_timing(plan):
    regions = Counter()
    main_ids = set()
    optional_ids = set()
    for screen in plan["screen_layouts"]:
        key = screen["id"]
        assert key not in main_ids and key not in optional_ids, key
        if screen["optional"]:
            optional_ids.add(key)
        else:
            main_ids.add(key)
            regions[int(key[:2])] += screen["first_clear_minutes"]
    assigned = [key for room in plan["levels"] for key in room["screen_ids"]]
    assert len(assigned) == len(main_ids) and set(assigned) == main_ids
    assert tuple(regions[i] for i in range(1, 18)) == EXPECTED
    assert plan["modes"][0]["clear_minutes"] == sum(EXPECTED)
    assert set(plan["reward_placements"]["integrity_tag_screens"]) <= optional_ids
    return len(main_ids), len(optional_ids)


def reachable(graph, order, ending, blocked=()):
    links = defaultdict(list)
    for edge in graph["links"]:
        start = edge["source"]
        end = edge["target"]
        needs = frozenset(edge["needs"])
        links[start].append((end, needs))
        if edge["both"]:
            links[end].append((start, needs))
    first = ("01A", frozenset(), ())
    pending = deque([first])
    seen = {first}
    encountered = set()
    while pending:
        at, flags, done = pending.popleft()
        encountered.add(at)
        if at == "17C" and ending in flags and "report_done" in flags:
            assert done == order
            return True, encountered
        next_states = [
            (target, flags, done)
            for target, need in links[at]
            if target not in blocked and need <= flags
        ]
        for grant in graph["grants_by_room"].get(at, []):
            name = grant["flag"]
            if name in flags or not set(grant["needs"]) <= flags:
                continue
            if set(grant.get("unless", [])) & flags:
                continue
            new_flags = flags - set(grant.get("removes", [])) | {name}
            if name in COMMISSIONING:
                if len(done) < len(order) and name == order[len(done)]:
                    next_states.append((at, new_flags, done + (name,)))
            else:
                if name == "route_locked":
                    new_flags |= {ending}
                next_states.append((at, new_flags, done))
        for new_state in next_states:
            if new_state not in seen:
                pending.append(new_state)
                seen.add(new_state)
    return False, encountered


def main():
    plan = json.loads(PLAN.read_text(encoding="utf-8"))
    main_count, optional_count = verify_timing(plan)
    graph = plan["traversal_graph"]
    lift = graph["grants_by_room"]["10C"]
    assert lift == [
        {
            "flag": "lift_cleared",
            "needs": ["sail", "spring_serial"],
            "removes": ["spring_serial"],
            "at": "10C05",
        }
    ]
    assert graph["grants_by_room"]["10B"][0]["at"] == "10B06"
    incoming = [r for r in graph["links"] if r["target"] == "10A"]
    assert incoming == [{"source": "08C", "target": "10A", "needs": ["sail"], "both": True}]

    for order in permutations(COMMISSIONING):
        for ending in ("east", "west"):
            completed, _ = reachable(graph, order, ending)
            assert completed, (order, ending)
            for cut in ("10A", "10B", "10C"):
                completed, encountered = reachable(graph, order, ending, blocked=(cut,))
                assert not completed and "12A" not in encountered, (order, ending, cut)
    print(f"{main_count} main screens, {optional_count} optional, {sum(EXPECTED)} main minutes.")
    print("All 12 commissioning-order/ending combinations reach the report and credits.")
    print("All 36 single-room cuts in region 10 block 12A and final completion.")
    print("Serial pickup at 10B06, consumed at 10C05, with 10A entered from 08C using sail.")


if __name__ == "__main__":
    main()
