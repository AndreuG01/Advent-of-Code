use std::collections::HashSet;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

type Points = HashSet<(i32, i32)>;

fn get_perimeter(points: &Points) -> usize {
    let mut perimeter = 0;
    for &(x, y) in points {
        let neighbours = [(x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)];
        perimeter += 4 - neighbours.iter().filter(|point| points.contains(point)).count();
    }
    perimeter
}

fn get_sides(points: &Points) -> usize {
    // A polygon has as many sides as corners, so count the corners of every
    // cell. Looking at two perpendicular neighbours (and the cell diagonal to
    // both): if neither is in the region it is an outer corner, and if both
    // are but the diagonal isn't it is an inner corner.
    let mut corners = 0;
    for &(x, y) in points {
        for (dx, dy) in [(-1, -1), (-1, 1), (1, -1), (1, 1)] {
            let side_a = points.contains(&(x + dx, y));
            let side_b = points.contains(&(x, y + dy));
            let diagonal = points.contains(&(x + dx, y + dy));
            if (!side_a && !side_b) || (side_a && side_b && !diagonal) {
                corners += 1;
            }
        }
    }
    corners
}

fn dfs(x: i32, y: i32, visited: &mut Points, grid: &[&[u8]]) -> Points {
    let (rows, cols) = (grid.len() as i32, grid[0].len() as i32);
    let plant_type = grid[x as usize][y as usize];
    let mut stack = vec![(x, y)];
    let mut region = HashSet::new();
    while let Some((cx, cy)) = stack.pop() {
        if !visited.insert((cx, cy)) {
            continue;
        }
        region.insert((cx, cy));
        for (dx, dy) in [(-1, 0), (1, 0), (0, -1), (0, 1)] {
            let (nx, ny) = (cx + dx, cy + dy);
            if nx >= 0 && nx < rows && ny >= 0 && ny < cols && grid[nx as usize][ny as usize] == plant_type {
                stack.push((nx, ny));
            }
        }
    }
    region
}

fn main() {
    let file_content = read_text();
    let grid: Vec<&[u8]> = file_content.lines().map(|line| line.as_bytes()).collect();

    let mut visited = HashSet::new();
    let mut part_1_res = 0;
    let mut part_2_res = 0;
    for r in 0..grid.len() as i32 {
        for c in 0..grid[0].len() as i32 {
            if !visited.contains(&(r, c)) {
                let region = dfs(r, c, &mut visited, &grid);
                part_1_res += region.len() * get_perimeter(&region);
                part_2_res += region.len() * get_sides(&region);
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
