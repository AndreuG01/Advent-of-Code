fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Every number in the text, with its sign
fn numbers(text: &str) -> Vec<i64> {
    let mut nums = vec![];
    let mut current = String::new();
    for c in text.chars().chain(" ".chars()) {
        if c.is_ascii_digit() || (c == '-' && current.is_empty()) {
            current.push(c);
        } else {
            if let Ok(num) = current.parse() {
                nums.push(num);
            }
            current.clear();
        }
    }
    nums
}

#[derive(Clone)]
struct Monkey {
    items: Vec<i64>,
    operation: Vec<String>,
    divisible_test: i64,
    true_dest: usize,
    false_dest: usize,
    inspect_items: i64,
}

impl Monkey {
    fn compute_level(&self, worry_level: i64) -> i64 {
        let value = |text: &String| if text == "old" { worry_level } else { text.parse().unwrap() };
        let one = value(&self.operation[0]);
        let two = value(&self.operation[2]);
        if self.operation[1] == "+" { one + two } else { one * two }
    }
}

fn compute_monkeys(original: &[Monkey], part_a: bool) -> i64 {
    let mut monkeys = original.to_vec();
    let modulo: i64 = monkeys.iter().map(|monkey| monkey.divisible_test).product();

    for _ in 0..(if part_a { 20 } else { 10000 }) {
        for i in 0..monkeys.len() {
            let items = std::mem::take(&mut monkeys[i].items);
            for item in items {
                let mut worry_level = monkeys[i].compute_level(item);
                if part_a {
                    worry_level /= 3;
                } else {
                    worry_level %= modulo;
                }

                let dest = if worry_level % monkeys[i].divisible_test == 0 { monkeys[i].true_dest } else { monkeys[i].false_dest };
                monkeys[dest].items.push(worry_level);
                monkeys[i].inspect_items += 1;
            }
        }
    }

    let mut inspected: Vec<i64> = monkeys.iter().map(|monkey| monkey.inspect_items).collect();
    inspected.sort();
    inspected[inspected.len() - 1] * inspected[inspected.len() - 2]
}

fn main() {
    let file_content = read_text();

    let mut monkeys = vec![];
    for text in file_content.split("\n\n") {
        let lines: Vec<&str> = text.lines().collect();
        monkeys.push(Monkey {
            items: numbers(lines[1]),
            operation: lines[2].split("= ").nth(1).unwrap().split(' ').map(String::from).collect(),
            divisible_test: numbers(lines[3])[0],
            true_dest: numbers(lines[4])[0] as usize,
            false_dest: numbers(lines[5])[0] as usize,
            inspect_items: 0,
        });
    }

    let part_1_res = compute_monkeys(&monkeys, true);
    let part_2_res = compute_monkeys(&monkeys, false);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
