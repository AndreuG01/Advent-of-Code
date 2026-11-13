use std::collections::BTreeMap;

fn is_part(c: u8) -> bool {
    c != b'.' && !c.is_ascii_digit()
}

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let text = std::fs::read_to_string(path).unwrap();
    let file_content: Vec<&[u8]> = text.lines().map(|line| line.as_bytes()).collect();

    let num_rows = file_content.len() as i64;
    let num_cols = file_content[0].len() as i64;

    let mut part_1_res = 0;
    let mut part_2_res = 0;
    let mut gear_info: BTreeMap<i64, Vec<u64>> = BTreeMap::new();

    for i in 0..num_rows {
        let line = file_content[i as usize];
        let mut j = 0;
        while j < num_cols {
            if !line[j as usize].is_ascii_digit() {
                j += 1;
                continue;
            }
            let start = j;
            let mut num = 0;
            while j < num_cols && line[j as usize].is_ascii_digit() {
                num = num * 10 + (line[j as usize] - b'0') as u64;
                j += 1;
            }
            let end = j - 1;

            // Look at every cell around the number
            let mut is_part_number = false;
            for row in i - 1..=i + 1 {
                for col in start - 1..=end + 1 {
                    if row < 0 || row >= num_rows || col < 0 || col >= num_cols {
                        continue;
                    }
                    if row == i && col >= start && col <= end {
                        continue;
                    }
                    let sym = file_content[row as usize][col as usize];
                    is_part_number = is_part_number || is_part(sym);
                    if sym == b'*' {
                        gear_info.entry(row * num_cols + col).or_default().push(num);
                    }
                }
            }
            if is_part_number {
                part_1_res += num;
            }
        }
    }

    for val in gear_info.values() {
        if val.len() == 2 {
            part_2_res += val[0] * val[1];
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
