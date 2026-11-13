fn solve(positions: &[(i64, i64)], increase: i64, double_rows: &[i64], double_cols: &[i64]) -> i64 {
    let mut res = 0;
    for i in 0..positions.len() {
        for j in i + 1..positions.len() {
            let (row_a, col_a) = positions[i];
            let (row_b, col_b) = positions[j];

            let rows = double_rows.iter().filter(|row| row_a.min(row_b) <= **row && **row <= row_a.max(row_b)).count();
            let cols = double_cols.iter().filter(|col| col_a.min(col_b) <= **col && **col <= col_a.max(col_b)).count();
            let length = (rows + cols) as i64;

            // Manhattan distance between the pair of galaxies
            res += (row_a - row_b).abs() + (col_a - col_b).abs() + length * increase;
        }
    }
    res
}

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let text = std::fs::read_to_string(path).unwrap();
    let file_content: Vec<&[u8]> = text.lines().map(|line| line.as_bytes()).collect();

    // First, expand the input
    let mut double_rows = vec![];
    let mut double_cols = vec![];

    for (i, line) in file_content.iter().enumerate() {
        if !line.contains(&b'#') {
            double_rows.push(i as i64);
        }
    }

    for j in 0..file_content[0].len() {
        if file_content.iter().all(|line| line[j] != b'#') {
            double_cols.push(j as i64);
        }
    }

    // Store positions where galaxies are included
    let mut positions = vec![];
    for (i, line) in file_content.iter().enumerate() {
        for (j, c) in line.iter().enumerate() {
            if *c == b'#' {
                positions.push((i as i64, j as i64));
            }
        }
    }

    println!("Part 1 res: {}", solve(&positions, 1, &double_rows, &double_cols));
    println!("Part 2 res: {}", solve(&positions, 999999, &double_rows, &double_cols));
}
