fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn group_sizes(password: &[u8]) -> Vec<i32> {
    // The digits never decrease, so equal digits are always next to each other
    let mut sizes = vec![1];
    for i in 1..password.len() {
        if password[i] == password[i - 1] {
            *sizes.last_mut().unwrap() += 1;
        } else {
            sizes.push(1);
        }
    }
    sizes
}

fn never_decreases(password: &[u8]) -> bool {
    password.windows(2).all(|pair| pair[1] >= pair[0])
}

fn main() {
    let file_content = read_text();
    let range: Vec<i32> = file_content.split('-').map(|value| value.parse().unwrap()).collect();

    let mut part_1_res = 0;
    let mut part_2_res = 0;
    for number in range[0]..=range[1] {
        let password = number.to_string();
        if !never_decreases(password.as_bytes()) {
            continue;
        }
        let sizes = group_sizes(password.as_bytes());
        if *sizes.iter().max().unwrap() >= 2 {
            part_1_res += 1;
        }
        if sizes.contains(&2) {
            part_2_res += 1;
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
