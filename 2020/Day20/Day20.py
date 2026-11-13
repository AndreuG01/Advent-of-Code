import sys
from collections import defaultdict

file_content = open(sys.argv[1]).read().strip()

part_1_res = 1
part_2_res = 0

tiles = {}
for block in file_content.split("\n\n"):
    lines = block.splitlines()
    tiles[int(lines[0][5:-1])] = lines[1:]  # e.g. "Tile 2311:"


def borders(tile: list) -> list:
    # Top, right, bottom and left
    return [tile[0], "".join(row[-1] for row in tile), tile[-1], "".join(row[0] for row in tile)]


def canonical(border: str) -> str:
    # A flipped tile has its border reversed, so both ways count as the same border
    return min(border, border[::-1])


# tiles_with[border] = the IDs of the tiles that have that border
tiles_with = defaultdict(list)
for tile_id, tile in tiles.items():
    for border in borders(tile):
        tiles_with[canonical(border)].append(tile_id)

# The corners are the tiles with two borders that match nothing
corners = []
for tile_id, tile in tiles.items():
    if sum(len(tiles_with[canonical(border)]) == 1 for border in borders(tile)) == 2:
        corners.append(tile_id)
        part_1_res *= tile_id


def rotate(tile: list) -> list:
    return ["".join(row[col] for row in reversed(tile)) for col in range(len(tile[0]))]


def orientations(tile: list) -> list:
    # The four rotations of the tile, and the same flipped
    res = []
    for _ in range(4):
        tile = rotate(tile)
        res.append(tile)
        res.append([row[::-1] for row in tile])
    return res


def is_outer(border: str) -> bool:
    return len(tiles_with[canonical(border)]) == 1


def neighbour(tile_id: int, border: str, side: int) -> tuple[int, list]:
    # The other tile with that border, turned so its side (0 top, 3 left) is that border
    other_id = [other for other in tiles_with[canonical(border)] if other != tile_id][0]
    for tile in orientations(tiles[other_id]):
        if borders(tile)[side] == border:
            return other_id, tile


# Part 2: start at a corner turned to be the top left one, and go on from there
size = int(len(tiles) ** 0.5)
for tile in orientations(tiles[corners[0]]):
    if is_outer(borders(tile)[0]) and is_outer(borders(tile)[3]):
        first_id, first_tile = corners[0], tile
        break

image = []
for tile_row in range(size):
    row_tiles = [(first_id, first_tile)]
    for _ in range(size - 1):
        tile_id, tile = row_tiles[-1]
        row_tiles.append(neighbour(tile_id, borders(tile)[1], 3))
    if tile_row < size - 1:
        first_id, first_tile = neighbour(first_id, borders(first_tile)[2], 0)

    # Without the borders of the tiles
    for line in range(1, len(row_tiles[0][1]) - 1):
        image.append("".join(tile[line][1:-1] for _, tile in row_tiles))

MONSTER = [
    "                  # ",
    "#    ##    ##    ###",
    " #  #  #  #  #  #   ",
]
monster_cells = [(r, c) for r, line in enumerate(MONSTER) for c, char in enumerate(line) if char == "#"]

# Only one orientation of the image has monsters
for picture in orientations(image):
    found = set()
    for row in range(len(picture) - len(MONSTER) + 1):
        for col in range(len(picture[0]) - len(MONSTER[0]) + 1):
            if all(picture[row + r][col + c] == "#" for r, c in monster_cells):
                found.update((row + r, col + c) for r, c in monster_cells)
    if found:
        part_2_res = sum(line.count("#") for line in picture) - len(found)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
