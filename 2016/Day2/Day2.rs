fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn is_key(keypad: &[Vec<char>], row: i32, col: i32) -> bool {
    row >= 0
        && (row as usize) < keypad.len()
        && col >= 0
        && (col as usize) < keypad[row as usize].len()
        && keypad[row as usize][col as usize] != ' '
}

fn bathroom_code(keypad: &[&str], file_content: &str) -> String {
    let keypad: Vec<Vec<char>> = keypad.iter().map(|line| line.chars().collect()).collect();

    // Both keypads start on the 5
    let row = keypad.iter().position(|line| line.contains(&'5')).unwrap();
    let col = keypad[row].iter().position(|&key| key == '5').unwrap();
    let (mut row, mut col) = (row as i32, col as i32);

    let mut code = String::new();
    for line in file_content.lines() {
        for movement in line.chars() {
            let (dr, dc) = match movement {
                'U' => (-1, 0),
                'D' => (1, 0),
                'L' => (0, -1),
                _ => (0, 1),
            };
            if is_key(&keypad, row + dr, col + dc) {
                // moves off the keypad are ignored
                row += dr;
                col += dc;
            }
        }
        code.push(keypad[row as usize][col as usize]);
    }
    code
}

fn main() {
    let file_content = read_text();

    let square_keypad = ["123", "456", "789"];
    let diamond_keypad = ["  1  ", " 234 ", "56789", " ABC ", "  D  "];

    println!("Part 1 res: {}", bathroom_code(&square_keypad, &file_content));
    println!("Part 2 res: {}", bathroom_code(&diamond_keypad, &file_content));
}
