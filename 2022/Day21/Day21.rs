use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

type Monkeys = HashMap<String, Vec<String>>;

fn evaluate(monkeys: &Monkeys, name: &str) -> i64 {
    let job = &monkeys[name];
    if job.len() == 1 {
        return job[0].parse().unwrap();
    }
    let left = evaluate(monkeys, &job[0]);
    let right = evaluate(monkeys, &job[2]);
    match job[1].as_str() {
        "+" => left + right,
        "-" => left - right,
        "*" => left * right,
        _ => left / right,
    }
}

fn depends_on_human(monkeys: &Monkeys, name: &str) -> bool {
    if name == "humn" {
        return true;
    }
    let job = &monkeys[name];
    job.len() == 3 && (depends_on_human(monkeys, &job[0]) || depends_on_human(monkeys, &job[2]))
}

// Goes down the side with humn, undoing each operation so that name gives target
fn solve_human(monkeys: &Monkeys, name: &str, target: i64) -> i64 {
    if name == "humn" {
        return target;
    }
    let job = &monkeys[name];
    if depends_on_human(monkeys, &job[0]) {
        let right = evaluate(monkeys, &job[2]);
        let new_target = match job[1].as_str() {
            "+" => target - right,
            "-" => target + right,
            "*" => target / right,
            _ => target * right,
        };
        return solve_human(monkeys, &job[0], new_target);
    }
    let left = evaluate(monkeys, &job[0]);
    let new_target = match job[1].as_str() {
        "+" => target - left,
        "-" => left - target,
        "*" => target / left,
        _ => left / target,
    };
    solve_human(monkeys, &job[2], new_target)
}

fn main() {
    let file_content = read_text();

    let mut monkeys = HashMap::new();
    for line in file_content.lines() {
        let (name, job) = line.split_once(": ").unwrap();
        monkeys.insert(name.to_string(), job.split(' ').map(String::from).collect::<Vec<String>>());
    }

    let part_1_res = evaluate(&monkeys, "root");

    let root = &monkeys["root"];
    let part_2_res = if depends_on_human(&monkeys, &root[0]) {
        solve_human(&monkeys, &root[0], evaluate(&monkeys, &root[2]))
    } else {
        solve_human(&monkeys, &root[2], evaluate(&monkeys, &root[0]))
    };

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
