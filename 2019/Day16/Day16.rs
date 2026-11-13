fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn phase(signal: &[i32]) -> Vec<i32> {
    // The pattern of output i is blocks of i + 1 values: 0, 1, 0, -1.
    // With running sums, each block is a single subtraction
    let size = signal.len();
    let mut sums = vec![0; size + 1];
    for i in 0..size {
        sums[i + 1] = sums[i] + signal[i];
    }
    let mut result = vec![];
    for i in 0..size {
        let block = i + 1;
        let mut total = 0;
        let mut sign = 1;
        let mut start = i;
        while start < size {
            total += sign * (sums[(start + block).min(size)] - sums[start]);
            sign = -sign;
            start += 2 * block;
        }
        result.push(total.abs() % 10);
    }
    result
}

fn main() {
    let file_content = read_text();
    let digits: Vec<i32> = file_content.bytes().map(|c| (c - b'0') as i32).collect();

    let mut signal = digits.clone();
    for _ in 0..100 {
        signal = phase(&signal);
    }
    let part_1_res: String = signal[..8].iter().map(|digit| digit.to_string()).collect();

    // The message is in the second half of the signal. There the pattern is only
    // zeros and then ones, so each digit is the sum of itself and all the next ones
    let offset: usize = file_content[..7].parse().unwrap();
    let total_size = digits.len() * 10000;
    let mut part_2_res = "0".to_string();
    if total_size / 2 <= offset && offset < total_size {
        let mut tail: Vec<i32> = (offset..total_size).rev().map(|i| digits[i % digits.len()]).collect();
        for _ in 0..100 {
            let mut sum = 0;
            for value in tail.iter_mut() {
                sum = (sum + *value) % 10;
                *value = sum;
            }
        }
        part_2_res = tail.iter().rev().take(8).map(|digit| digit.to_string()).collect();
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
