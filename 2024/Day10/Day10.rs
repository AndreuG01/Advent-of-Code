use std::collections::HashSet;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Returns how many paths reach a 9 from (x, y), noting which 9s they end in
fn find_all_paths(x: usize, y: usize, grid: &[Vec<u8>], destinations: &mut HashSet<(usize, usize)>) -> i32 {
    if grid[x][y] == b'9' {
        destinations.insert((x, y));
        return 1;
    }
    let mut paths = 0;
    for (dx, dy) in [(-1, 0), (1, 0), (0, -1), (0, 1)] {
        let (nx, ny) = (x as i32 + dx, y as i32 + dy);
        if nx >= 0 && nx < grid.len() as i32 && ny >= 0 && ny < grid[0].len() as i32 {
            let (nx, ny) = (nx as usize, ny as usize);
            if grid[nx][ny] == grid[x][y] + 1 {
                paths += find_all_paths(nx, ny, grid, destinations);
            }
        }
    }
    paths
}

fn main() {
    let file_content = read_text();
    let grid: Vec<Vec<u8>> = file_content.lines().map(|line| line.as_bytes().to_vec()).collect();

    let mut part_1_res = 0;
    let mut part_2_res = 0;
    for i in 0..grid.len() {
        for j in 0..grid[0].len() {
            if grid[i][j] == b'0' {
                let mut destinations = HashSet::new();
                part_2_res += find_all_paths(i, j, &grid, &mut destinations);
                part_1_res += destinations.len();
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
