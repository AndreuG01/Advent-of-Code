fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// The letters found walking from (i, j) in the direction (di, dj), or "" if it leaves the grid
fn word_at(content: &[Vec<u8>], i: i32, j: i32, di: i32, dj: i32, length: i32) -> Vec<u8> {
    let mut word = vec![];
    for tmp in 0..length {
        let (x, y) = (i + di * tmp, j + dj * tmp);
        if x < 0 || y < 0 || x >= content.len() as i32 || y >= content[0].len() as i32 {
            return vec![];
        }
        word.push(content[x as usize][y as usize]);
    }
    word
}

fn part_1(content: &[Vec<u8>]) -> i32 {
    let directions = [(0, 1), (0, -1), (1, 0), (-1, 0), (1, 1), (1, -1), (-1, 1), (-1, -1)];
    let mut res = 0;
    for i in 0..content.len() as i32 {
        for j in 0..content[0].len() as i32 {
            for (di, dj) in directions {
                if word_at(content, i, j, di, dj, 4) == b"XMAS" {
                    res += 1;
                }
            }
        }
    }
    res
}

fn part_2(content: &[Vec<u8>]) -> i32 {
    let mut res = 0;
    for i in 1..content.len() as i32 - 1 {
        for j in 1..content[0].len() as i32 - 1 {
            // Both diagonals through the middle A have to read MAS or SAM
            let first = word_at(content, i - 1, j - 1, 1, 1, 3);
            let second = word_at(content, i - 1, j + 1, 1, -1, 3);
            if (first == b"MAS" || first == b"SAM") && (second == b"MAS" || second == b"SAM") {
                res += 1;
            }
        }
    }
    res
}

fn main() {
    let text = read_text();
    let file_content: Vec<Vec<u8>> = text.lines().map(|line| line.as_bytes().to_vec()).collect();

    println!("Part 1 res: {}", part_1(&file_content));
    println!("Part 2 res: {}", part_2(&file_content));
}
