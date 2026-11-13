fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn is_triangle(sides: [i32; 3]) -> bool {
    let mut sides = sides;
    sides.sort();
    sides[0] + sides[1] > sides[2]
}

fn main() {
    let file_content = read_text();

    let rows: Vec<[i32; 3]> = file_content
        .lines()
        .map(|line| {
            let sides: Vec<i32> = line.split_whitespace().map(|side| side.parse().unwrap()).collect();
            [sides[0], sides[1], sides[2]]
        })
        .collect();

    let part_1_res = rows.iter().filter(|row| is_triangle(**row)).count();

    // Part 2: every three rows hold three triangles, one per column
    let mut part_2_res = 0;
    for three in rows.chunks_exact(3) {
        for col in 0..3 {
            if is_triangle([three[0][col], three[1][col], three[2][col]]) {
                part_2_res += 1;
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
