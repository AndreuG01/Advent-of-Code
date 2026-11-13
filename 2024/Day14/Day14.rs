use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn print_grid(num_rows: i32, num_cols: i32, positions: &[(i32, i32)]) {
    let mut pos_dict = HashMap::new();
    for position in positions {
        *pos_dict.entry(*position).or_insert(0) += 1;
    }
    for x in 0..num_rows {
        let mut row = String::new();
        for y in 0..num_cols {
            match pos_dict.get(&(x, y)) {
                Some(count) => row += &count.to_string(),
                None => row.push('.'),
            }
        }
        println!("{}", row);
    }
}

fn part_1(num_rows: i32, num_cols: i32, final_positions: &[(i32, i32)]) -> i64 {
    let (mut first, mut second, mut third, mut fourth) = (0, 0, 0, 0);
    for &(x, y) in final_positions {
        if x < num_rows / 2 && y < num_cols / 2 {
            first += 1;
        }
        if x > num_rows / 2 && y < num_cols / 2 {
            second += 1;
        }
        if x < num_rows / 2 && y > num_cols / 2 {
            third += 1;
        }
        if x > num_rows / 2 && y > num_cols / 2 {
            fourth += 1;
        }
    }
    first * second * third * fourth
}

fn get_connected_components(num_rows: i32, num_cols: i32, positions: &[(i32, i32)]) -> i32 {
    let mut grid = vec![vec![0; num_cols as usize]; num_rows as usize];
    for &(r, c) in positions {
        grid[r as usize][c as usize] = 1;
    }

    let mut count = 0;
    for &(start_row, start_col) in positions {
        if grid[start_row as usize][start_col as usize] != 1 {
            continue;
        }
        count += 1;
        // Visited cells are marked with a 2
        let mut queue = vec![(start_row, start_col)];
        grid[start_row as usize][start_col as usize] = 2;
        while let Some((r, c)) = queue.pop() {
            for (dr, dc) in [(-1, 0), (1, 0), (0, -1), (0, 1)] {
                let (nr, nc) = (r + dr, c + dc);
                if nr >= 0 && nr < num_rows && nc >= 0 && nc < num_cols && grid[nr as usize][nc as usize] == 1 {
                    grid[nr as usize][nc as usize] = 2;
                    queue.push((nr, nc));
                }
            }
        }
    }
    count
}

fn main() {
    let file_content = read_text();

    let mut positions = vec![];
    let mut velocities = vec![];
    for line in file_content.lines() {
        // "p=0,4 v=3,-3"
        let (p, v) = line.split_once(' ').unwrap();
        let (y, x) = p[2..].split_once(',').unwrap();
        let (vy, vx) = v[2..].split_once(',').unwrap();
        positions.push((x.parse::<i32>().unwrap(), y.parse::<i32>().unwrap()));
        velocities.push((vx.parse::<i32>().unwrap(), vy.parse::<i32>().unwrap()));
    }

    let num_rows = positions.iter().map(|position| position.0).max().unwrap() + 1;
    let num_cols = positions.iter().map(|position| position.1).max().unwrap() + 1;

    let num_steps = 10000;
    let mut part_1_res = 0;
    let mut part_2_res = 0;
    let mut part_2_positions = vec![];
    for i in 0..num_steps {
        for (position, velocity) in positions.iter_mut().zip(&velocities) {
            position.0 = (position.0 + velocity.0).rem_euclid(num_rows);
            position.1 = (position.1 + velocity.1).rem_euclid(num_cols);
        }
        if i == 99 {
            part_1_res = part_1(num_rows, num_cols, &positions);
        }
        if get_connected_components(num_rows, num_cols, &positions) <= 300 {
            // 300 found by trial and error
            part_2_res = i + 1;
            part_2_positions = positions.clone();
            break;
        }
    }

    println!("Part 1 res: {}", part_1_res);
    print_grid(num_rows, num_cols, &part_2_positions);
    println!("Part 2 res: {}", part_2_res);
}
