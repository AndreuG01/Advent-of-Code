fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn tile(diagram: &[Vec<char>], row: i32, col: i32) -> char {
    if row >= 0 && (row as usize) < diagram.len() && col >= 0 && (col as usize) < diagram[row as usize].len() {
        return diagram[row as usize][col as usize];
    }
    ' '
}

fn main() {
    let file_content = read_text();
    let diagram: Vec<Vec<char>> = file_content.lines().map(|line| line.chars().collect()).collect();

    let mut part_1_res = String::new();
    let mut part_2_res = 0;

    let mut row = 0;
    let mut col = diagram[0].iter().position(|&c| c == '|').unwrap() as i32;
    let (mut d_row, mut d_col) = (1, 0);
    while tile(&diagram, row, col) != ' ' {
        let current = tile(&diagram, row, col);
        if current.is_alphabetic() {
            part_1_res.push(current);
        } else if current == '+' {
            // Turn left or right, whichever side has a line
            if tile(&diagram, row + d_col, col + d_row) != ' ' {
                (d_row, d_col) = (d_col, d_row);
            } else {
                (d_row, d_col) = (-d_col, -d_row);
            }
        }
        row += d_row;
        col += d_col;
        part_2_res += 1;
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
