use std::cmp::Reverse;
use std::collections::BinaryHeap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

type Matrix = Vec<Vec<u32>>;

// Dijkstra: always continue from the cheapest point reached so far
fn lowest_risk(risk_matrix: &Matrix) -> u32 {
    let num_rows = risk_matrix.len();
    let num_columns = risk_matrix[0].len();
    let mut best_risk = vec![vec![u32::MAX; num_columns]; num_rows];
    best_risk[0][0] = 0;

    let mut queue = BinaryHeap::from([Reverse((0, 0usize, 0usize))]);
    while let Some(Reverse((risk, row, column))) = queue.pop() {
        if row == num_rows - 1 && column == num_columns - 1 {
            return risk;
        }
        if risk > best_risk[row][column] {
            continue;
        }
        for (i, j) in [(row + 1, column), (row.wrapping_sub(1), column), (row, column + 1), (row, column.wrapping_sub(1))] {
            if i >= num_rows || j >= num_columns {
                continue;
            }
            let new_risk = risk + risk_matrix[i][j];
            if new_risk < best_risk[i][j] {
                best_risk[i][j] = new_risk;
                queue.push(Reverse((new_risk, i, j)));
            }
        }
    }
    panic!("No path");
}

fn main() {
    let file_content = read_text();

    let risk_matrix: Matrix = file_content.lines().map(|line| line.chars().map(|c| c.to_digit(10).unwrap()).collect()).collect();
    let num_rows = risk_matrix.len();
    let num_columns = risk_matrix[0].len();

    // The real cave is the map repeated 5 times in each direction, with risks going up by one each time
    let mut full_matrix = vec![vec![0; num_columns * 5]; num_rows * 5];
    for i in 0..num_rows * 5 {
        for j in 0..num_columns * 5 {
            let risk = risk_matrix[i % num_rows][j % num_columns] + (i / num_rows + j / num_columns) as u32;
            full_matrix[i][j] = (risk - 1) % 9 + 1; // 9 wraps back to 1
        }
    }

    let part_1_res = lowest_risk(&risk_matrix);
    let part_2_res = lowest_risk(&full_matrix);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
