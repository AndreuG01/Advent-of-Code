use std::collections::HashSet;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn neighbors(row: usize, column: usize, all_points: &[Vec<u32>]) -> Vec<(usize, usize)> {
    let (row, column) = (row as i32, column as i32);
    [(row, column - 1), (row, column + 1), (row - 1, column), (row + 1, column)]
        .iter()
        .filter(|(i, j)| *i >= 0 && *i < all_points.len() as i32 && *j >= 0 && *j < all_points[0].len() as i32)
        .map(|(i, j)| (*i as usize, *j as usize))
        .collect()
}

fn size_bassin(row: usize, column: usize, all_points: &[Vec<u32>], visited: &mut HashSet<(usize, usize)>) -> usize {
    if all_points[row][column] == 9 || !visited.insert((row, column)) {
        return 0;
    }
    let mut total = 1;
    for (i, j) in neighbors(row, column, all_points) {
        total += size_bassin(i, j, all_points, visited);
    }
    total
}

fn main() {
    let file_content = read_text();

    let all_points: Vec<Vec<u32>> = file_content.lines().map(|line| line.chars().map(|c| c.to_digit(10).unwrap()).collect()).collect();

    let mut part_1_res = 0;
    let mut bassin_sizes = vec![];
    let mut visited = HashSet::new();

    for row in 0..all_points.len() {
        for column in 0..all_points[0].len() {
            let current_point = all_points[row][column];
            if neighbors(row, column, &all_points).iter().all(|(i, j)| current_point < all_points[*i][*j]) {
                part_1_res += current_point + 1;
                bassin_sizes.push(size_bassin(row, column, &all_points, &mut visited));
            }
        }
    }

    bassin_sizes.sort();
    let part_2_res: usize = bassin_sizes.iter().rev().take(3).product();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
