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
        let nums: Vec<i32> = line.split(|c| c == '-' || c == ',').map(|num| num.parse().unwrap()).collect();
        let (a1, a2, b1, b2) = (nums[0], nums[1], nums[2], nums[3]);
        if (b1 >= a1 && b2 <= a2) || (a1 >= b1 && a2 <= b2) {
            part_1_res += 1;
        }
        if !(a2 < b1 || a1 > b2) {
            part_2_res += 1;
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
