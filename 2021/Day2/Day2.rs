fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn main() {
    let file_content = read_text();

    let (mut horizontal_count, mut vertical_count) = (0i64, 0i64);
    let (mut horizontal_count_2, mut vertical_count_2, mut aim) = (0i64, 0i64, 0i64);

    for line in file_content.lines() {
        let (direction, number) = line.split_once(' ').unwrap();
        let number: i64 = number.parse().unwrap();
        match direction {
            "forward" => {
                horizontal_count += number;
                horizontal_count_2 += number;
                vertical_count_2 += number * aim;
            }
            "down" => {
                vertical_count += number;
                aim += number;
            }
            _ => {
                vertical_count -= number;
                aim -= number;
            }
        }
    }

    let part_1_res = horizontal_count * vertical_count;
    let part_2_res = horizontal_count_2 * vertical_count_2;

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
