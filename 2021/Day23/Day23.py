import sys
import heapq

file_content = open(sys.argv[1]).read().splitlines()

HALLWAY = 11
ROOM_COLUMNS = [2, 4, 6, 8]
STEP_ENERGY = [1, 10, 100, 1000]


def hallway_clear(burrow: str, start: int, end: int) -> bool:
    # start itself is not checked, as the amphipod moving can be there
    step = 1 if start < end else -1
    return all([burrow[i] == "." for i in range(start + step, end + step, step)])


def swap(burrow: str, first: int, second: int) -> str:
    chars = list(burrow)
    chars[first], chars[second] = chars[second], chars[first]
    return "".join(chars)


def next_moves(burrow: str, energy: int, depth: int) -> list:
    # The burrow is the 11 hallway positions and then each room from top to bottom
    moves = []

    # From the hallway into its room, only if the room has no strangers
    for position in range(HALLWAY):
        amphipod = burrow[position]
        if amphipod == ".": continue
        room = ord(amphipod) - ord("A")
        room_start = HALLWAY + room * depth
        room_content = burrow[room_start:room_start + depth]
        if room_content.replace(".", "").replace(amphipod, "") != "": continue
        if not hallway_clear(burrow, position, ROOM_COLUMNS[room]): continue
        spot = room_content.rfind(".")
        steps = abs(position - ROOM_COLUMNS[room]) + spot + 1
        moves.append((energy + steps * STEP_ENERGY[room], swap(burrow, position, room_start + spot)))

    # From the top of a room to the hallway, unless everybody there is already home
    for room in range(4):
        room_start = HALLWAY + room * depth
        room_content = burrow[room_start:room_start + depth]
        occupants = room_content.replace(".", "")
        if occupants.replace(chr(ord("A") + room), "") == "": continue
        top = depth - len(occupants)
        amphipod = room_content[top]
        for position in range(HALLWAY):
            if position in ROOM_COLUMNS: continue
            if burrow[ROOM_COLUMNS[room]] != "." or not hallway_clear(burrow, ROOM_COLUMNS[room], position): continue
            steps = abs(position - ROOM_COLUMNS[room]) + top + 1
            moves.append((energy + steps * STEP_ENERGY[ord(amphipod) - ord("A")], swap(burrow, room_start + top, position)))

    return moves


def least_energy(rows: list) -> int:
    # Dijkstra: always continue from the burrow that has spent the least energy so far
    depth = len(rows)
    start = "." * HALLWAY + "".join([row[3 + 2 * room] for room in range(4) for row in rows])
    goal = "." * HALLWAY + "".join(["ABCD"[room] * depth for room in range(4)])

    best_energy = {start: 0}
    queue = [(0, start)]
    while queue:
        energy, burrow = heapq.heappop(queue)
        if burrow == goal: return energy
        if energy > best_energy[burrow]: continue
        for next_energy, next_burrow in next_moves(burrow, energy, depth):
            if next_energy < best_energy.get(next_burrow, float("inf")):
                best_energy[next_burrow] = next_energy
                heapq.heappush(queue, (next_energy, next_burrow))


rows = [line for line in file_content if len([char for char in line if char in "ABCD"]) == 4]

part_1_res = least_energy(rows)
# The two folded lines of the diagram go between the two rows of the input
part_2_res = least_energy([rows[0], "  #D#C#B#A#", "  #D#B#A#C#", rows[1]])


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
