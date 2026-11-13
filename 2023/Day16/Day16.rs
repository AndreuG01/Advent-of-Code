type Direction = (i64, i64);

fn next_directions(tile: u8, direction: Direction) -> Vec<Direction> {
    let (row_dir, col_dir) = direction;
    match tile {
        b'/' => vec![(-col_dir, -row_dir)],
        b'\\' => vec![(col_dir, row_dir)],
        b'|' if col_dir != 0 => vec![(-1, 0), (1, 0)],
        b'-' if row_dir != 0 => vec![(0, -1), (0, 1)],
        _ => vec![direction],
    }
}

// Bit of a direction in the seen grid
fn direction_bit(direction: Direction) -> u8 {
    match direction {
        (-1, _) => 1,
        (1, _) => 2,
        (_, -1) => 4,
        _ => 8,
    }
}

fn energized(grid: &[&[u8]], start_row: i64, start_col: i64, start_direction: Direction) -> usize {
    let num_rows = grid.len() as i64;
    let num_cols = grid[0].len() as i64;
    let mut seen = vec![vec![0u8; num_cols as usize]; num_rows as usize];
    let mut beams = vec![(start_row, start_col, start_direction)];

    while let Some((row, col, direction)) = beams.pop() {
        if row < 0 || row >= num_rows || col < 0 || col >= num_cols {
            continue;
        }
        let bit = direction_bit(direction);
        if seen[row as usize][col as usize] & bit != 0 {
            continue;
        }
        seen[row as usize][col as usize] |= bit;
        for new_direction in next_directions(grid[row as usize][col as usize], direction) {
            beams.push((row + new_direction.0, col + new_direction.1, new_direction));
        }
    }

    seen.iter().map(|row| row.iter().filter(|tile| **tile != 0).count()).sum()
}

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let text = std::fs::read_to_string(path).unwrap();
    let file_content: Vec<&[u8]> = text.lines().map(|line| line.as_bytes()).collect();

    let num_rows = file_content.len() as i64;
    let num_cols = file_content[0].len() as i64;

    let part_1_res = energized(&file_content, 0, 0, (0, 1));

    // Part 2: the beam can enter from any edge tile, heading away from that edge
    let mut part_2_res = 0;
    for row in 0..num_rows {
        part_2_res = part_2_res.max(energized(&file_content, row, 0, (0, 1)));
        part_2_res = part_2_res.max(energized(&file_content, row, num_cols - 1, (0, -1)));
    }
    for col in 0..num_cols {
        part_2_res = part_2_res.max(energized(&file_content, 0, col, (1, 0)));
        part_2_res = part_2_res.max(energized(&file_content, num_rows - 1, col, (-1, 0)));
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
