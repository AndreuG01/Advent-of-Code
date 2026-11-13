fn main() {
    let path = std::env::args().nth(1).unwrap();
    let file_content = std::fs::read_to_string(path).unwrap();
    let digits = ["one", "two", "three", "four", "five", "six", "seven", "eight", "nine"];

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    for line in file_content.lines() {
        let mut nums_1 = vec![];
        let mut nums_2 = vec![];
        for (pos, c) in line.char_indices() {
            if let Some(num) = c.to_digit(10) {
                nums_1.push(num);
                nums_2.push(num);
            }
            for (digit, val) in digits.iter().enumerate() {
                if line[pos..].starts_with(val) {
                    nums_2.push(digit as u32 + 1);
                }
            }
        }
        if !nums_1.is_empty() {
            part_1_res += nums_1[0] * 10 + nums_1[nums_1.len() - 1];
        }
        if !nums_2.is_empty() {
            part_2_res += nums_2[0] * 10 + nums_2[nums_2.len() - 1];
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
