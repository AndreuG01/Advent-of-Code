use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn main() {
    let file_content = read_text();

    // The example uses a smaller screen
    let (width, height) = if input_path().contains("example") { (7, 3) } else { (50, 6) };
    let mut screen = vec![vec![false; width]; height];

    for line in file_content.lines() {
        let words: Vec<&str> = line.split(' ').collect();
        if words[0] == "rect" {
            // e.g. "rect 3x2"
            let (wide, tall) = words[1].split_once('x').unwrap();
            let (wide, tall): (usize, usize) = (wide.parse().unwrap(), tall.parse().unwrap());
            for row in screen.iter_mut().take(tall) {
                for pixel in row.iter_mut().take(wide) {
                    *pixel = true;
                }
            }
        } else {
            let index: usize = words[2][2..].parse().unwrap();
            let by: usize = words[4].parse().unwrap();
            if words[1] == "row" {
                // e.g. "rotate row y=0 by 4"
                screen[index].rotate_right(by % width);
            } else {
                // e.g. "rotate column x=1 by 1"
                let column: Vec<bool> = screen.iter().map(|row| row[index]).collect();
                for row in 0..height {
                    screen[row][index] = column[(row + height - by % height) % height];
                }
            }
        }
    }

    let part_1_res = screen.iter().flatten().filter(|&&pixel| pixel).count();

    // Part 2: the screen shows letters 5 columns wide, the last one usually empty
    let font = HashMap::from([
        (".##..#..#.#..#.####.#..#.#..#.", 'A'),
        ("###..#..#.###..#..#.#..#.###..", 'B'),
        (".##..#..#.#....#....#..#..##..", 'C'),
        ("####.#....###..#....#....####.", 'E'),
        ("####.#....###..#....#....#....", 'F'),
        (".##..#..#.#....#.##.#..#..###.", 'G'),
        ("#..#.#..#.####.#..#.#..#.#..#.", 'H'),
        (".###...#....#....#....#...###.", 'I'),
        ("..##....#....#....#.#..#..##..", 'J'),
        ("#..#.#.#..##...#.#..#.#..#..#.", 'K'),
        ("#....#....#....#....#....####.", 'L'),
        (".##..#..#.#..#.#..#.#..#..##..", 'O'),
        ("###..#..#.#..#.###..#....#....", 'P'),
        ("###..#..#.#..#.###..#.#..#..#.", 'R'),
        (".###.#....#.....##.....#.###..", 'S'),
        ("#..#.#..#.#..#.#..#.#..#..##..", 'U'),
        ("#...##...#.#.#...#....#....#..", 'Y'),
        ("####....#...#...#...#....####.", 'Z'),
    ]);

    let mut part_2_res = String::new();
    for start in (0..width - 4).step_by(5) {
        let mut shape = String::new();
        for row in &screen {
            for col in start..start + 5 {
                shape.push(if row[col] { '#' } else { '.' });
            }
        }
        part_2_res.push(*font.get(shape.as_str()).unwrap_or(&'?'));
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
