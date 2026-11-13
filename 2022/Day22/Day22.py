import sys
import re
from math import isqrt

file_content = open(sys.argv[1]).read().rstrip("\n")

board_text, path = file_content.split("\n\n")
board = board_text.split("\n")
width = max([len(row) for row in board])
board = [row.ljust(width) for row in board]

# How much to walk, and where to turn afterwards
steps = [(int(number), turn) for number, turn in re.findall(r"([0-9]+)([RL]?)", path)]

DI = [0, 1, 0, -1]
DJ = [1, 0, -1, 0]


def tile(i: int, j: int) -> str:
    if i < 0 or i >= len(board) or j < 0 or j >= width: return " "
    return board[i][j]


def turned(facing: int, turn: str) -> int:
    if turn == "R": return (facing + 1) % 4
    if turn == "L": return (facing + 3) % 4
    return facing


def password(i: int, j: int, facing: int) -> int:
    return 1000 * (i + 1) + 4 * (j + 1) + facing


def walk_flat() -> int:
    i, j, facing = 0, board[0].index("."), 0
    for number, turn in steps:
        for _ in range(number):
            next_i, next_j = i, j
            # Keep going around the map until coming back to a tile
            while True:
                next_i = (next_i + DI[facing]) % len(board)
                next_j = (next_j + DJ[facing]) % width
                if tile(next_i, next_j) != " ": break
            if tile(next_i, next_j) == "#": break
            i, j = next_i, next_j
        facing = turned(facing, turn)
    return password(i, j, facing)


def negate(a):
    return (-a[0], -a[1], -a[2])


def add(a, b):
    return (a[0] + b[0], a[1] + b[1], a[2] + b[2])


def scale(a, k):
    return (a[0] * k, a[1] * k, a[2] * k)


def dot(a, b):
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]


class Face:
    # A face of the cube, with its place in the map and how it sits in 3D:
    # right and down are the map directions, and normal points out of the cube
    def __init__(self, row, column, right, down, normal):
        self.row = row
        self.column = column
        self.right = right
        self.down = down
        self.normal = normal


def fold_cube(size: int):
    # Folds the map: walking over an edge of a face turns right, down and normal around that edge
    first_column = (len(board[0]) - len(board[0].lstrip())) // size
    faces = [Face(0, first_column, (1, 0, 0), (0, 1, 0), (0, 0, 1))]
    seen = {(0, first_column)}
    for face in faces:
        for direction in range(4):
            row = face.row + DI[direction]
            column = face.column + DJ[direction]
            if tile(row * size, column * size) == " " or (row, column) in seen: continue
            right, down, normal = face.right, face.down, face.normal
            if direction == 0: normal, right = face.right, negate(face.normal)
            if direction == 1: normal, down = face.down, negate(face.normal)
            if direction == 2: normal, right = negate(face.right), face.normal
            if direction == 3: normal, down = negate(face.down), face.normal
            faces.append(Face(row, column, right, down, normal))
            seen.add((row, column))
    return faces


def walk_cube() -> int:
    tiles = sum([len(row.replace(" ", "")) for row in board])
    size = isqrt(tiles // 6)
    faces = fold_cube(size)

    i, j, facing = 0, board[0].index("."), 0
    for number, turn in steps:
        for _ in range(number):
            next_i, next_j, next_facing = i + DI[facing], j + DJ[facing], facing
            same_face = next_i >= 0 and next_j >= 0 and next_i // size == i // size and next_j // size == j // size
            if not same_face:
                face = [f for f in faces if f.row == i // size and f.column == j // size][0]
                heading = [face.right, face.down, negate(face.right), negate(face.down)][facing]
                # Over the edge, the new face looks where we were heading and we now go against the old normal
                other = [f for f in faces if f.normal == heading][0]
                new_heading = negate(face.normal)

                # Tiles use doubled coordinates from the centre of the face, so that they are always integers
                position = add(scale(face.right, 2 * (j % size) + 1 - size), scale(face.down, 2 * (i % size) + 1 - size))
                along_edge = add(position, scale(heading, -dot(position, heading)))
                arrival = add(along_edge, scale(new_heading, 1 - size))
                next_i = other.row * size + (dot(arrival, other.down) + size - 1) // 2
                next_j = other.column * size + (dot(arrival, other.right) + size - 1) // 2
                next_facing = [other.right, other.down, negate(other.right), negate(other.down)].index(new_heading)

            if tile(next_i, next_j) == "#": break
            i, j, facing = next_i, next_j, next_facing
        facing = turned(facing, turn)
    return password(i, j, facing)


part_1_res = walk_flat()
part_2_res = walk_cube()


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
