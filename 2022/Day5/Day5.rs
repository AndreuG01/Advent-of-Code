fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn tops(stacks: &[Vec<char>]) -> String {
    stacks.iter().filter(|stack| !stack.is_empty()).map(|stack| stack[0]).collect()
}

fn main() {
    let file_content = std::fs::read_to_string(input_path()).unwrap();

    // Not using a stack since the input comes in reverse order: position 0 is the top
    let mut stacks_part1: Vec<Vec<char>> = vec![vec![]; 10];
    let mut stacks_part2: Vec<Vec<char>> = vec![vec![]; 10];
    let mut fill_done = false;

    for line in file_content.lines() {
        if line.starts_with("move") {
            let words: Vec<&str> = line.split(' ').collect();
            let how: usize = words[1].parse().unwrap();
            let from = words[3].parse::<usize>().unwrap() - 1;
            let to = words[5].parse::<usize>().unwrap() - 1;

            for _ in 0..how {
                let moved = stacks_part1[from].remove(0);
                stacks_part1[to].insert(0, moved);
            }
            let moved: Vec<char> = stacks_part2[from].drain(..how).collect();
            stacks_part2[to].splice(0..0, moved);
        } else {
            for (i, c) in line.chars().enumerate() {
                if c == '1' {
                    fill_done = true;
                }
                if !fill_done && c != ' ' && c != '[' && c != ']' {
                    stacks_part1[(i + 1) / 4].push(c);
                    stacks_part2[(i + 1) / 4].push(c);
                }
            }
        }
    }

    let part_1_res = tops(&stacks_part1);
    let part_2_res = tops(&stacks_part2);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
