fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Moves everybody of one herd at once. Returns if anybody moved.
fn move_herd(sea_floor: &mut Vec<Vec<char>>, herd: char, row_step: usize, column_step: usize) -> bool {
    let num_rows = sea_floor.len();
    let num_columns = sea_floor[0].len();
    let mut moves = vec![];
    for i in 0..num_rows {
        for j in 0..num_columns {
            let next_row = (i + row_step) % num_rows;
            let next_column = (j + column_step) % num_columns;
            if sea_floor[i][j] == herd && sea_floor[next_row][next_column] == '.' {
                moves.push((i, j, next_row, next_column));
            }
        }
    }
    for (i, j, next_row, next_column) in &moves {
        sea_floor[*i][*j] = '.';
        sea_floor[*next_row][*next_column] = herd;
    }
    !moves.is_empty()
}

fn main() {
    let file_content = read_text();

    let mut sea_floor: Vec<Vec<char>> = file_content.lines().map(|line| line.chars().collect()).collect();

    let mut part_1_res = 1;
    let part_2_res = 0; // Day 25 has no puzzle for part 2

    loop {
        let moved_east = move_herd(&mut sea_floor, '>', 0, 1);
        let moved_south = move_herd(&mut sea_floor, 'v', 1, 0);
        if !moved_east && !moved_south {
            break;
        }
        part_1_res += 1;
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
