fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn main() {
    let file_content = read_text();

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    for line in file_content.lines() {
        let row: Vec<i32> = line.split_whitespace().map(|value| value.parse().unwrap()).collect();
        part_1_res += row.iter().max().unwrap() - row.iter().min().unwrap();
        for a in &row {
            for b in &row {
                if a != b && a % b == 0 {
                    part_2_res += a / b;
                }
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
