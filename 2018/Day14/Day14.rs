fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn main() {
    let file_content = read_text();
    let num_recipes: usize = file_content.parse().unwrap();
    let target: Vec<usize> = file_content.chars().map(|digit| digit.to_digit(10).unwrap() as usize).collect();

    let mut scores: Vec<usize> = vec![3, 7];
    let mut elf_1 = 0;
    let mut elf_2 = 1;
    let mut matched = 0; // scores checked so far against the target
    let mut part_2_res = 0;

    while part_2_res == 0 || scores.len() < num_recipes + 10 {
        let total = scores[elf_1] + scores[elf_2];
        if total >= 10 {
            scores.push(total / 10);
        }
        scores.push(total % 10);
        elf_1 = (elf_1 + 1 + scores[elf_1]) % scores.len();
        elf_2 = (elf_2 + 1 + scores[elf_2]) % scores.len();

        // A round can add two scores, so look at every new position
        while part_2_res == 0 && matched + target.len() <= scores.len() {
            if scores[matched..matched + target.len()] == target[..] {
                part_2_res = matched;
            }
            matched += 1;
        }
    }

    let part_1_res: String = scores[num_recipes..num_recipes + 10].iter().map(|score| score.to_string()).collect();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
