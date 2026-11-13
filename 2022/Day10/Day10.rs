fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// The screen shows letters 4 wide and 6 tall, with 1 empty column between them
fn read_letters(screen: &[Vec<char>]) -> String {
    let font = [
        (".##.#..##..######..##..#", 'A'), ("###.#..####.#..##..####.", 'B'),
        (".##.#..##...#...#..#.##.", 'C'), ("#####...###.#...#...####", 'E'),
        ("#####...###.#...#...#...", 'F'), (".##.#..##...#.###..#.###", 'G'),
        ("#..##..######..##..##..#", 'H'), ("..##...#...#...##..#.##.", 'J'),
        ("#..##.#.##..#.#.#.#.#..#", 'K'), ("#...#...#...#...#...####", 'L'),
        (".##.#..##..##..##..#.##.", 'O'), ("###.#..##..####.#...#...", 'P'),
        ("###.#..##..####.#.#.#..#", 'R'), (".####...#....##....####.", 'S'),
        ("#..##..##..##..##..#.##.", 'U'), ("####...#..#..#..#...####", 'Z'),
    ];
    let mut letters = String::new();
    for start in (0..40).step_by(5) {
        let shape: String = screen.iter().flat_map(|row| row[start..start + 4].iter()).collect();
        let found = font.iter().find(|letter| letter.0 == shape);
        letters.push(found.map_or('?', |letter| letter.1));
    }
    letters
}

fn main() {
    let file_content = read_text();

    let mut screen = vec![vec!['.'; 40]; 6];
    let mut cycles: i32 = 0;
    let mut target_cycles = 20;
    let mut num_register: i32 = 1;
    let mut part_1_res = 0;

    for line in file_content.lines() {
        let ticks = if line.starts_with("addx") { 2 } else { 1 };
        for _ in 0..ticks {
            cycles += 1;
            let row = ((cycles - 1) / 40 % 6) as usize;
            let column = (cycles - 1) % 40;
            if (column - num_register).abs() <= 1 {
                screen[row][column as usize] = '#';
            }
            if cycles == target_cycles {
                part_1_res += cycles * num_register;
                target_cycles += 40;
            }
        }
        if ticks == 2 {
            num_register += line.split(' ').nth(1).unwrap().parse::<i32>().unwrap();
        }
    }

    let part_2_res = read_letters(&screen);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
