use std::collections::{BTreeMap, HashSet};

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn main() {
    let file_content = read_text();
    let lines: Vec<&[u8]> = file_content.lines().map(|line| line.as_bytes()).collect();

    let max_x = lines.len() as i32 - 1;
    let max_y = lines[0].len() as i32 - 1;
    let in_bounds = |x: i32, y: i32| x >= 0 && x <= max_x && y >= 0 && y <= max_y;

    let mut antennas: BTreeMap<u8, Vec<(i32, i32)>> = BTreeMap::new();
    for (x, line) in lines.iter().enumerate() {
        for (y, &character) in line.iter().enumerate() {
            if character != b'.' {
                antennas.entry(character).or_default().push((x as i32, y as i32));
            }
        }
    }

    let num_generate = lines.len() as i32;
    let mut antinodes_1 = HashSet::new();
    let mut antinodes_2 = HashSet::new();
    for vals in antennas.values() {
        for i in 0..vals.len() {
            for j in i + 1..vals.len() {
                let (x1, y1) = vals[i];
                let (x2, y2) = vals[j];
                let (offset_x, offset_y) = (x2 - x1, y2 - y1);

                for antinode in [(x1 - offset_x, y1 - offset_y), (x2 + offset_x, y2 + offset_y)] {
                    if in_bounds(antinode.0, antinode.1) {
                        antinodes_1.insert(antinode);
                    }
                }

                for t in 0..num_generate {
                    for tmp in [(x1 - offset_x * t, y1 - offset_y * t), (x2 + offset_x * t, y2 + offset_y * t)] {
                        if in_bounds(tmp.0, tmp.1) {
                            antinodes_2.insert(tmp);
                        }
                    }
                }
            }
        }
    }

    println!("Part 1 res: {}", antinodes_1.len());
    println!("Part 2 res: {}", antinodes_2.len());
}
