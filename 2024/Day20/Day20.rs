fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// How many cheats of at most max_cheat moves save at least 100 picoseconds
fn cheat_savings(max_cheat: i32, track: &[(i32, i32)], distance: &[Vec<i32>]) -> i32 {
    let (rows, cols) = (distance.len() as i32, distance[0].len() as i32);
    let mut res = 0;
    // A cheat goes in a straight line through walls from one track tile to
    // another one at most max_cheat moves away (Manhattan distance). It saves
    // the part of the track it skips minus the moves the cheat itself takes.
    for &(x, y) in track {
        for dx in -max_cheat..=max_cheat {
            let rest = max_cheat - dx.abs();
            for dy in -rest..=rest {
                let (tx, ty) = (x + dx, y + dy);
                if tx < 0 || tx >= rows || ty < 0 || ty >= cols || distance[tx as usize][ty as usize] < 0 {
                    continue;
                }
                let saved = distance[tx as usize][ty as usize] - distance[x as usize][y as usize] - dx.abs() - dy.abs();
                if saved >= 100 {
                    res += 1;
                }
            }
        }
    }
    res
}

fn main() {
    let file_content = read_text();
    let grid: Vec<&[u8]> = file_content.lines().map(|line| line.as_bytes()).collect();

    let (mut start_pos, mut end_pos) = ((0, 0), (0, 0));
    for (x, line) in grid.iter().enumerate() {
        for (y, &char) in line.iter().enumerate() {
            if char == b'S' {
                start_pos = (x as i32, y as i32);
            } else if char == b'E' {
                end_pos = (x as i32, y as i32);
            }
        }
    }

    // There is a single path from S to E, so walk it and store how many
    // picoseconds it takes to reach every tile of the track
    let mut distance = vec![vec![-1; grid[0].len()]; grid.len()];
    distance[start_pos.0 as usize][start_pos.1 as usize] = 0;
    let mut track = vec![start_pos];
    let mut current = start_pos;
    while current != end_pos {
        let (x, y) = current;
        for (nx, ny) in [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)] {
            if grid[nx as usize][ny as usize] != b'#' && distance[nx as usize][ny as usize] < 0 {
                distance[nx as usize][ny as usize] = track.len() as i32;
                track.push((nx, ny));
                current = (nx, ny);
                break;
            }
        }
    }

    println!("Part 1 res: {}", cheat_savings(2, &track, &distance));
    // Part 2: cheats can now last up to 20 picoseconds
    println!("Part 2 res: {}", cheat_savings(20, &track, &distance));
}
