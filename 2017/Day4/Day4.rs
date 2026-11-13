use std::collections::HashSet;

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
        let words: Vec<&str> = line.split_whitespace().collect();
        if words.iter().collect::<HashSet<_>>().len() == words.len() {
            part_1_res += 1;
        }

        // Anagrams have the same letters once sorted
        let sorted_words: HashSet<Vec<char>> = words
            .iter()
            .map(|word| {
                let mut letters: Vec<char> = word.chars().collect();
                letters.sort();
                letters
            })
            .collect();
        if sorted_words.len() == words.len() {
            part_2_res += 1;
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
