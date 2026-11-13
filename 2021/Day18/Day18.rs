fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// A number is stored as its regular numbers in order, each as (value, depth)
type Number = Vec<(u32, u32)>;

fn parse_number(line: &str) -> Number {
    let mut number = vec![];
    let mut depth = 0;
    for c in line.chars() {
        match c {
            '[' => depth += 1,
            ']' => depth -= 1,
            ',' => {}
            _ => number.push((c.to_digit(10).unwrap(), depth)),
        }
    }
    number
}

fn explode(number: &mut Number) -> bool {
    for i in 0..number.len() - 1 {
        if number[i].1 > 4 {
            let left = number[i].0;
            let right = number[i + 1].0;
            if i > 0 {
                number[i - 1].0 += left;
            }
            if i + 2 < number.len() {
                number[i + 2].0 += right;
            }
            number.remove(i + 1);
            number[i] = (0, 4);
            return true;
        }
    }
    false
}

fn split(number: &mut Number) -> bool {
    for i in 0..number.len() {
        let (value, depth) = number[i];
        if value >= 10 {
            number[i] = (value / 2, depth + 1);
            number.insert(i + 1, (value - value / 2, depth + 1));
            return true;
        }
    }
    false
}

fn add(first: &Number, second: &Number) -> Number {
    let mut number: Number = first.iter().chain(second).map(|(value, depth)| (*value, depth + 1)).collect();
    // Explodes always go first, splits only when there is nothing to explode
    while explode(&mut number) || split(&mut number) {}
    number
}

fn magnitude(original: &Number) -> u32 {
    let mut number = original.clone();
    while number.len() > 1 {
        // The deepest numbers always come in pairs
        let deepest = number.iter().map(|element| element.1).max().unwrap();
        for i in 0..number.len() - 1 {
            if number[i].1 == deepest && number[i + 1].1 == deepest {
                let value = 3 * number[i].0 + 2 * number[i + 1].0;
                number.remove(i + 1);
                number[i] = (value, deepest - 1);
                break;
            }
        }
    }
    number[0].0
}

fn main() {
    let file_content = read_text();

    let numbers: Vec<Number> = file_content.lines().map(parse_number).collect();

    let mut total = numbers[0].clone();
    for number in &numbers[1..] {
        total = add(&total, number);
    }
    let part_1_res = magnitude(&total);

    let mut part_2_res = 0;
    for i in 0..numbers.len() {
        for j in 0..numbers.len() {
            if i != j {
                part_2_res = part_2_res.max(magnitude(&add(&numbers[i], &numbers[j])));
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
