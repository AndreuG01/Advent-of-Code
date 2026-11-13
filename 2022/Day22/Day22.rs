use std::collections::HashSet;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

type Vec3 = [i32; 3];

fn negate(a: Vec3) -> Vec3 {
    [-a[0], -a[1], -a[2]]
}

fn add(a: Vec3, b: Vec3) -> Vec3 {
    [a[0] + b[0], a[1] + b[1], a[2] + b[2]]
}

fn scale(a: Vec3, k: i32) -> Vec3 {
    [a[0] * k, a[1] * k, a[2] * k]
}

fn dot(a: Vec3, b: Vec3) -> i32 {
    a[0] * b[0] + a[1] * b[1] + a[2] * b[2]
}

// A face of the cube, with its place in the map and how it sits in 3D:
// right and down are the map directions, and normal points out of the cube
#[derive(Clone, Copy)]
struct Face {
    row: i32,
    column: i32,
    right: Vec3,
    down: Vec3,
    normal: Vec3,
}

const DI: [i32; 4] = [0, 1, 0, -1];
const DJ: [i32; 4] = [1, 0, -1, 0];

fn tile(board: &[Vec<u8>], i: i32, j: i32) -> u8 {
    if i < 0 || i >= board.len() as i32 || j < 0 || j >= board[0].len() as i32 {
        return b' ';
    }
    board[i as usize][j as usize]
}

fn turned(facing: usize, turn: char) -> usize {
    match turn {
        'R' => (facing + 1) % 4,
        'L' => (facing + 3) % 4,
        _ => facing,
    }
}

fn password(i: i32, j: i32, facing: usize) -> i32 {
    1000 * (i + 1) + 4 * (j + 1) + facing as i32
}

fn first_open(board: &[Vec<u8>]) -> i32 {
    board[0].iter().position(|c| *c == b'.').unwrap() as i32
}

fn walk_flat(board: &[Vec<u8>], steps: &[(i32, char)]) -> i32 {
    let (rows, columns) = (board.len() as i32, board[0].len() as i32);
    let (mut i, mut j, mut facing) = (0, first_open(board), 0);
    for (number, turn) in steps {
        for _ in 0..*number {
            let (mut next_i, mut next_j) = (i, j);
            // Keep going around the map until coming back to a tile
            loop {
                next_i = (next_i + DI[facing]).rem_euclid(rows);
                next_j = (next_j + DJ[facing]).rem_euclid(columns);
                if tile(board, next_i, next_j) != b' ' {
                    break;
                }
            }
            if tile(board, next_i, next_j) == b'#' {
                break;
            }
            i = next_i;
            j = next_j;
        }
        facing = turned(facing, *turn);
    }
    password(i, j, facing)
}

// Folds the map: walking over an edge of a face turns right, down and normal around that edge
fn fold_cube(board: &[Vec<u8>], size: i32) -> Vec<Face> {
    let first_column = board[0].iter().position(|c| *c != b' ').unwrap() as i32 / size;
    let mut faces = vec![Face { row: 0, column: first_column, right: [1, 0, 0], down: [0, 1, 0], normal: [0, 0, 1] }];
    let mut seen = HashSet::from([(0, first_column)]);
    let mut current = 0;
    while current < faces.len() {
        let face = faces[current];
        for direction in 0..4 {
            let (row, column) = (face.row + DI[direction], face.column + DJ[direction]);
            if tile(board, row * size, column * size) == b' ' || seen.contains(&(row, column)) {
                continue;
            }
            let mut next = Face { row, column, ..face };
            match direction {
                0 => { next.normal = face.right; next.right = negate(face.normal); }
                1 => { next.normal = face.down; next.down = negate(face.normal); }
                2 => { next.normal = negate(face.right); next.right = face.normal; }
                _ => { next.normal = negate(face.down); next.down = face.normal; }
            }
            faces.push(next);
            seen.insert((row, column));
        }
        current += 1;
    }
    faces
}

fn walk_cube(board: &[Vec<u8>], steps: &[(i32, char)]) -> i32 {
    let tiles = board.iter().flatten().filter(|c| **c != b' ').count();
    let size = ((tiles / 6) as f64).sqrt() as i32;
    let faces = fold_cube(board, size);

    let (mut i, mut j, mut facing) = (0, first_open(board), 0);
    for (number, turn) in steps {
        for _ in 0..*number {
            let (mut next_i, mut next_j, mut next_facing) = (i + DI[facing], j + DJ[facing], facing);
            let same_face = next_i >= 0 && next_j >= 0 && next_i / size == i / size && next_j / size == j / size;
            if !same_face {
                let face = faces.iter().find(|f| f.row == i / size && f.column == j / size).unwrap();
                let heading = [face.right, face.down, negate(face.right), negate(face.down)][facing];
                // Over the edge, the new face looks where we were heading and we now go against the old normal
                let other = faces.iter().find(|f| f.normal == heading).unwrap();
                let new_heading = negate(face.normal);

                // Tiles use doubled coordinates from the centre of the face, so that they are always integers
                let position = add(scale(face.right, 2 * (j % size) + 1 - size), scale(face.down, 2 * (i % size) + 1 - size));
                let along_edge = add(position, scale(heading, -dot(position, heading)));
                let arrival = add(along_edge, scale(new_heading, 1 - size));
                next_i = other.row * size + (dot(arrival, other.down) + size - 1) / 2;
                next_j = other.column * size + (dot(arrival, other.right) + size - 1) / 2;
                next_facing = [other.right, other.down, negate(other.right), negate(other.down)].iter().position(|v| *v == new_heading).unwrap();
            }
            if tile(board, next_i, next_j) == b'#' {
                break;
            }
            i = next_i;
            j = next_j;
            facing = next_facing;
        }
        facing = turned(facing, *turn);
    }
    password(i, j, facing)
}

fn main() {
    let file_content = std::fs::read_to_string(input_path()).unwrap();

    let (board_text, path) = file_content.trim_end().split_once("\n\n").unwrap();
    let width = board_text.lines().map(|line| line.len()).max().unwrap();
    let board: Vec<Vec<u8>> = board_text
        .lines()
        .map(|line| {
            let mut row = line.as_bytes().to_vec();
            row.resize(width, b' ');
            row
        })
        .collect();

    // How much to walk, and where to turn afterwards
    let mut steps = vec![];
    let mut number = 0;
    for c in path.chars() {
        if let Some(digit) = c.to_digit(10) {
            number = number * 10 + digit as i32;
        } else {
            steps.push((number, c));
            number = 0;
        }
    }
    steps.push((number, ' '));

    let part_1_res = walk_flat(&board, &steps);
    let part_2_res = walk_cube(&board, &steps);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
