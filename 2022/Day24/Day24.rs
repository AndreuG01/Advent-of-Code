use std::collections::HashSet;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// The blizzards never change, so look back in the map instead of moving them
fn is_free(valley: &[Vec<u8>], row: i32, column: i32, time: i32) -> bool {
    let (rows, columns) = (valley.len() as i32, valley[0].len() as i32);
    if row < 0 || row >= rows || valley[row as usize][column as usize] == b'#' {
        return false;
    }
    if row == 0 || row == rows - 1 {
        return true; // the blizzards never reach the entrance and the exit
    }

    let (height, width) = (rows - 2, columns - 2);
    let (r, c) = (row - 1, column - 1);
    let (line, col) = (row as usize, column as usize);
    valley[line][(1 + (c - time).rem_euclid(width)) as usize] != b'>'
        && valley[line][(1 + (c + time) % width) as usize] != b'<'
        && valley[(1 + (r - time).rem_euclid(height)) as usize][col] != b'v'
        && valley[(1 + (r + time) % height) as usize][col] != b'^'
}

// Breadth first search, minute by minute. Returns the minute of arrival.
fn travel(valley: &[Vec<u8>], from: (i32, i32), to: (i32, i32), start_time: i32) -> i32 {
    let mut time = start_time;
    let mut positions = HashSet::from([from]);
    loop {
        time += 1;
        let mut next_positions = HashSet::new();
        for (row, column) in &positions {
            for (i, j) in [(0, 0), (1, 0), (-1, 0), (0, 1), (0, -1)] {
                if is_free(valley, row + i, column + j, time) {
                    next_positions.insert((row + i, column + j));
                }
            }
        }
        if next_positions.contains(&to) {
            return time;
        }
        positions = next_positions;
    }
}

fn main() {
    let file_content = read_text();

    let valley: Vec<Vec<u8>> = file_content.lines().map(|line| line.bytes().collect()).collect();
    let last = valley.len() - 1;
    let start = (0, valley[0].iter().position(|c| *c == b'.').unwrap() as i32);
    let goal = (last as i32, valley[last].iter().position(|c| *c == b'.').unwrap() as i32);

    let part_1_res = travel(&valley, start, goal, 0);
    let back = travel(&valley, goal, start, part_1_res);
    let part_2_res = travel(&valley, start, goal, back);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
