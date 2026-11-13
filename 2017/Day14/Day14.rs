use std::collections::HashSet;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// The 16 dense numbers of a knot hash, as one 128 bit value
fn knot_hash(text: &str) -> u128 {
    let mut lengths: Vec<usize> = text.bytes().map(|byte| byte as usize).collect();
    lengths.extend([17, 31, 73, 47, 23]);

    let mut marks: Vec<u8> = (0..=255).collect();
    let (mut position, mut skip) = (0, 0);
    for _ in 0..64 {
        for &length in &lengths {
            for i in 0..length / 2 {
                marks.swap((position + i) % 256, (position + length - 1 - i) % 256);
            }
            position = (position + length + skip) % 256;
            skip += 1;
        }
    }

    let mut bits = 0;
    for block in marks.chunks(16) {
        let dense = block.iter().fold(0, |value, mark| value ^ mark);
        bits = bits << 8 | dense as u128;
    }
    bits
}

fn main() {
    let file_content = read_text();

    let rows: Vec<Vec<char>> = (0..128)
        .map(|row| format!("{:0128b}", knot_hash(&format!("{}-{}", file_content, row))).chars().collect())
        .collect();

    let part_1_res: usize = rows.iter().map(|row| row.iter().filter(|&&bit| bit == '1').count()).sum();
    let mut part_2_res = 0;

    // Every used square that is still unseen starts a new region
    let mut seen: HashSet<(i32, i32)> = HashSet::new();
    for row in 0..128 {
        for col in 0..128 {
            if rows[row as usize][col as usize] == '0' || seen.contains(&(row, col)) {
                continue;
            }
            part_2_res += 1;
            seen.insert((row, col));
            let mut pending = vec![(row, col)];
            while let Some((r, c)) = pending.pop() {
                for (next_r, next_c) in [(r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)] {
                    if !(0..128).contains(&next_r) || !(0..128).contains(&next_c) {
                        continue;
                    }
                    if rows[next_r as usize][next_c as usize] == '1' && seen.insert((next_r, next_c)) {
                        pending.push((next_r, next_c));
                    }
                }
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
