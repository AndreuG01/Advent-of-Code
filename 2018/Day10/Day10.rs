use std::collections::HashSet;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Every integer in a line, with its sign when it has one
fn numbers_in(line: &str) -> Vec<i64> {
    let chars: Vec<char> = line.chars().collect();
    let mut numbers = vec![];
    let mut i = 0;
    while i < chars.len() {
        let negative = chars[i] == '-' && i + 1 < chars.len() && chars[i + 1].is_ascii_digit();
        if chars[i].is_ascii_digit() || negative {
            let mut end = i + negative as usize;
            let mut value = 0i64;
            while end < chars.len() && chars[end].is_ascii_digit() {
                value = value * 10 + chars[end].to_digit(10).unwrap() as i64;
                end += 1;
            }
            numbers.push(if negative { -value } else { value });
            i = end;
        } else {
            i += 1;
        }
    }
    numbers
}

// Each letter is 6 wide and 10 tall, one row after the other
const FONT: [(&str, char); 15] = [
    ("..##.. .#..#. #....# #....# #....# ###### #....# #....# #....# #....#", 'A'),
    ("#####. #....# #....# #....# #####. #....# #....# #....# #....# #####.", 'B'),
    (".####. #....# #..... #..... #..... #..... #..... #..... #....# .####.", 'C'),
    ("###### #..... #..... #..... #####. #..... #..... #..... #..... ######", 'E'),
    ("###### #..... #..... #..... #####. #..... #..... #..... #..... #.....", 'F'),
    (".####. #....# #..... #..... #..... #..### #....# #....# #...## .###.#", 'G'),
    ("#....# #....# #....# #....# ###### #....# #....# #....# #....# #....#", 'H'),
    ("...### ....#. ....#. ....#. ....#. ....#. ....#. #...#. #...#. .###..", 'J'),
    ("#....# #...#. #..#.. #.#... ##.... ##.... #.#... #..#.. #...#. #....#", 'K'),
    ("#..... #..... #..... #..... #..... #..... #..... #..... #..... ######", 'L'),
    ("#....# ##...# ##...# #.#..# #.#..# #..#.# #..#.# #...## #...## #....#", 'N'),
    ("#####. #....# #....# #....# #####. #..... #..... #..... #..... #.....", 'P'),
    ("#####. #....# #....# #....# #####. #..#.. #...#. #...#. #....# #....#", 'R'),
    ("#....# #....# .#..#. .#..#. ..##.. ..##.. .#..#. .#..#. #....# #....#", 'X'),
    ("###### .....# .....# ....#. ...#.. ..#... .#.... #..... #..... ######", 'Z'),
];

fn height_at(points: &[Vec<i64>], second: i64) -> i64 {
    let ys: Vec<i64> = points.iter().map(|p| p[1] + p[3] * second).collect();
    ys.iter().max().unwrap() - ys.iter().min().unwrap()
}

fn main() {
    let file_content = read_text();
    // e.g. "position=< 9,  1> velocity=< 0,  2>"
    let points: Vec<Vec<i64>> = file_content.lines().map(numbers_in).collect();

    // The points come together and then spread again: the message is at the smallest height
    let mut second = 0;
    while height_at(&points, second + 1) < height_at(&points, second) {
        second += 1;
    }

    let stars: HashSet<(i64, i64)> = points.iter().map(|p| (p[0] + p[2] * second, p[1] + p[3] * second)).collect();
    let min_x = stars.iter().map(|s| s.0).min().unwrap();
    let max_x = stars.iter().map(|s| s.0).max().unwrap();
    let min_y = stars.iter().map(|s| s.1).min().unwrap();
    let max_y = stars.iter().map(|s| s.1).max().unwrap();

    // Letters are 6 wide with 2 columns between them
    let mut message = String::new();
    let mut left = min_x;
    while left <= max_x {
        let mut rows = vec![];
        for y in min_y..=max_y {
            let row: String = (left..left + 6).map(|x| if stars.contains(&(x, y)) { '#' } else { '.' }).collect();
            rows.push(row);
        }
        let shape = rows.join(" ");
        message.push(FONT.iter().find(|(rows, _)| *rows == shape).map_or('?', |(_, letter)| *letter));
        left += 8;
    }

    println!("Part 1 res: {}", message);
    println!("Part 2 res: {}", second);
}
