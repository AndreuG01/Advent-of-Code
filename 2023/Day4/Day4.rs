fn numbers(text: &str) -> Vec<u32> {
    text.split_whitespace().map(|num| num.parse().unwrap()).collect()
}

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let file_content = std::fs::read_to_string(path).unwrap();
    let lines: Vec<&str> = file_content.lines().collect();

    let mut part_1_res: u64 = 0;
    let mut copies = vec![1u64; lines.len()]; // copies[i] = how many instances of card i we have

    for (i, line) in lines.iter().enumerate() {
        let (win_text, my_text) = line.split_once(':').unwrap().1.split_once('|').unwrap();
        let win_nums = numbers(win_text);
        let my_nums = numbers(my_text);

        let points = my_nums.iter().filter(|num| win_nums.contains(num)).count();
        if points > 0 {
            part_1_res += 1 << (points - 1);
        }

        // Every instance of this card wins one copy of each of the next cards
        for j in i + 1..(i + 1 + points).min(lines.len()) {
            copies[j] += copies[i];
        }
    }

    let part_2_res: u64 = copies.iter().sum();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
