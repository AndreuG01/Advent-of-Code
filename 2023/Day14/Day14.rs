use std::collections::HashMap;

type Grid = Vec<Vec<u8>>;

fn tilt_north(grid: &mut Grid) {
    for col in 0..grid[0].len() {
        let mut free = 0; // First row a rock rolling north can reach
        for row in 0..grid.len() {
            if grid[row][col] == b'#' {
                free = row + 1;
            } else if grid[row][col] == b'O' {
                grid[row][col] = b'.';
                grid[free][col] = b'O';
                free += 1;
            }
        }
    }
}

// Clockwise: after this, the old west side is the new north side
fn rotate(grid: &Grid) -> Grid {
    (0..grid[0].len()).map(|j| grid.iter().rev().map(|row| row[j]).collect()).collect()
}

fn total_load(grid: &Grid) -> usize {
    let mut res = 0;
    for (i, row) in grid.iter().enumerate() {
        res += row.iter().filter(|c| **c == b'O').count() * (grid.len() - i);
    }
    res
}

fn spin_cycle(mut grid: Grid) -> Grid {
    for _ in 0..4 {
        // North, west, south and east
        tilt_north(&mut grid);
        grid = rotate(&grid);
    }
    grid
}

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let text = std::fs::read_to_string(path).unwrap();
    let file_content: Grid = text.lines().map(|line| line.as_bytes().to_vec()).collect();

    let mut grid = file_content.clone();
    tilt_north(&mut grid);
    let part_1_res = total_load(&grid);

    // The platform ends up repeating itself, so only the position in the loop matters
    let total_cycles = 1000000000;
    let mut grid = file_content;
    let mut seen: HashMap<Grid, usize> = HashMap::new();
    let mut loads = vec![];
    let mut cycle = 0;
    let part_2_res = loop {
        if let Some(start) = seen.get(&grid) {
            let loop_length = cycle - start;
            break loads[start + (total_cycles - start) % loop_length];
        }
        seen.insert(grid.clone(), cycle);
        loads.push(total_load(&grid));
        grid = spin_cycle(grid);
        cycle += 1;
    };

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
