fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn count_zero_freq(numbers: &[&str]) -> Vec<usize> {
    let mut zeros = vec![0; numbers[0].len()];
    for number in numbers {
        for (i, c) in number.chars().enumerate() {
            if c == '0' {
                zeros[i] += 1;
            }
        }
    }
    zeros
}

fn find_rating(file_content: &[&str], most_common: bool) -> u32 {
    let mut numbers = file_content.to_vec();
    let mut idx_to_compare = 0;
    while numbers.len() != 1 {
        // Every time that we remove elements, we have to recalculate the frequencies
        let zeros_win = count_zero_freq(&numbers)[idx_to_compare] > numbers.len() / 2;
        let keep = if zeros_win == most_common { b'0' } else { b'1' };
        numbers.retain(|number| number.as_bytes()[idx_to_compare] == keep);
        idx_to_compare += 1;
    }
    u32::from_str_radix(numbers[0], 2).unwrap()
}

fn main() {
    let text = read_text();
    let file_content: Vec<&str> = text.lines().collect();

    let mut gamma_rate = String::new();
    let mut epsilon_rate = String::new();
    for zeros in count_zero_freq(&file_content) {
        if zeros > file_content.len() / 2 {
            gamma_rate.push('0');
            epsilon_rate.push('1');
        } else {
            gamma_rate.push('1');
            epsilon_rate.push('0');
        }
    }

    let part_1_res = u32::from_str_radix(&gamma_rate, 2).unwrap() * u32::from_str_radix(&epsilon_rate, 2).unwrap();
    let part_2_res = find_rating(&file_content, true) * find_rating(&file_content, false);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
