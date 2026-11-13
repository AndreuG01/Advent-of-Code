fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn rotate_left(chars: &[char], steps: i32) -> Vec<char> {
    let size = chars.len() as i32;
    let steps = steps.rem_euclid(size) as usize;
    let mut res = chars.to_vec();
    res.rotate_left(steps);
    res
}

fn rotate_on_letter(chars: &[char], letter: char) -> Vec<char> {
    let index = chars.iter().position(|&c| c == letter).unwrap() as i32;
    let steps = 1 + index + if index >= 4 { 1 } else { 0 };
    rotate_left(chars, -steps)
}

fn number(word: &str) -> usize {
    word.parse().unwrap()
}

fn letter(word: &str) -> char {
    word.chars().next().unwrap()
}

fn apply(chars: &[char], words: &[&str]) -> Vec<char> {
    let mut chars = chars.to_vec();
    if words[0] == "swap" && words[1] == "position" {
        chars.swap(number(words[2]), number(words[5]));
    } else if words[0] == "swap" {
        let x = chars.iter().position(|&c| c == letter(words[2])).unwrap();
        let y = chars.iter().position(|&c| c == letter(words[5])).unwrap();
        chars.swap(x, y);
    } else if words[0] == "rotate" && words[1] == "based" {
        chars = rotate_on_letter(&chars, letter(words[6]));
    } else if words[0] == "rotate" {
        let steps = number(words[2]) as i32;
        chars = rotate_left(&chars, if words[1] == "left" { steps } else { -steps });
    } else if words[0] == "reverse" {
        chars[number(words[2])..=number(words[4])].reverse();
    } else {
        // move
        let moved = chars.remove(number(words[2]));
        chars.insert(number(words[5]), moved);
    }
    chars
}

fn undo(chars: &[char], words: &[&str]) -> Vec<char> {
    if words[0] == "rotate" && words[1] == "based" {
        // No direct inverse: look for the rotation that would have given this
        for steps in 0..chars.len() as i32 {
            let candidate = rotate_left(chars, steps);
            if rotate_on_letter(&candidate, letter(words[6])) == chars {
                return candidate;
            }
        }
    } else if words[0] == "rotate" {
        let steps = number(words[2]) as i32;
        return rotate_left(chars, if words[1] == "left" { -steps } else { steps });
    } else if words[0] == "move" {
        let mut chars = chars.to_vec();
        let moved = chars.remove(number(words[5]));
        chars.insert(number(words[2]), moved);
        return chars;
    }
    apply(chars, words) // swaps and reversals undo themselves
}

fn main() {
    let file_content = read_text();

    // The example scrambles a shorter password
    let is_example = input_path().contains("example");
    let password = if is_example { "abcde" } else { "abcdefgh" };
    let scrambled = if is_example { "decab" } else { "fbgdceah" };

    let operations: Vec<Vec<&str>> = file_content.lines().map(|line| line.split(' ').collect()).collect();

    let mut chars: Vec<char> = password.chars().collect();
    for words in &operations {
        chars = apply(&chars, words);
    }
    let part_1_res: String = chars.iter().collect();

    let mut chars: Vec<char> = scrambled.chars().collect();
    for words in operations.iter().rev() {
        chars = undo(&chars, words);
    }
    let part_2_res: String = chars.iter().collect();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
