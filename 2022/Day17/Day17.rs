use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

const WIDE: i32 = 7;
const PROFILE_ROWS: usize = 32;

// Each rock as its cells, from its bottom left corner
const ROCKS: [&[(i32, i32)]; 5] = [
    &[(0, 0), (1, 0), (2, 0), (3, 0)],
    &[(1, 0), (0, 1), (1, 1), (2, 1), (1, 2)],
    &[(0, 0), (1, 0), (2, 0), (2, 1), (2, 2)],
    &[(0, 0), (0, 1), (0, 2), (0, 3)],
    &[(0, 0), (1, 0), (0, 1), (1, 1)],
];

fn fits(rock: &[(i32, i32)], x: i32, y: i32, chamber: &[u8]) -> bool {
    for (cell_x, cell_y) in rock {
        let (cell_x, cell_y) = (x + cell_x, y + cell_y);
        if cell_x < 0 || cell_x >= WIDE || cell_y < 0 {
            return false;
        }
        if (cell_y as usize) < chamber.len() && chamber[cell_y as usize] & (1 << cell_x) != 0 {
            return false;
        }
    }
    true
}

fn tower_height(jets: &[u8], total_rocks: i64) -> i64 {
    let mut chamber: Vec<u8> = vec![]; // every row is a bitmask of its cells
    let mut seen: HashMap<(i64, usize, Vec<u8>), (i64, i64)> = HashMap::new();
    let mut rock_num = 0;
    let mut skipped_height = 0;
    let mut jet = 0;

    while rock_num < total_rocks {
        let rock = ROCKS[(rock_num % 5) as usize];
        let mut x = 2;
        let mut y = chamber.len() as i32 + 3;
        loop {
            let push = if jets[jet] == b'>' { 1 } else { -1 };
            jet = (jet + 1) % jets.len();
            if fits(rock, x + push, y, &chamber) {
                x += push;
            }
            if !fits(rock, x, y - 1, &chamber) {
                break;
            }
            y -= 1;
        }
        for (cell_x, cell_y) in rock {
            let row = (y + cell_y) as usize;
            while chamber.len() <= row {
                chamber.push(0);
            }
            chamber[row] |= 1 << (x + cell_x);
        }
        rock_num += 1;

        // Same rock, same jet and same top of the tower: everything repeats from here, so skip whole cycles
        if skipped_height == 0 && chamber.len() >= PROFILE_ROWS {
            let key = (rock_num % 5, jet, chamber[chamber.len() - PROFILE_ROWS..].to_vec());
            if let Some((seen_rocks, seen_height)) = seen.get(&key) {
                let cycle_rocks = rock_num - seen_rocks;
                let cycle_height = chamber.len() as i64 - seen_height;
                let cycles = (total_rocks - rock_num) / cycle_rocks;
                rock_num += cycles * cycle_rocks;
                skipped_height = cycles * cycle_height;
            } else {
                seen.insert(key, (rock_num, chamber.len() as i64));
            }
        }
    }
    chamber.len() as i64 + skipped_height
}

fn main() {
    let file_content = read_text();
    let jets = file_content.as_bytes();

    let part_1_res = tower_height(jets, 2022);
    let part_2_res = tower_height(jets, 1000000000000);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
