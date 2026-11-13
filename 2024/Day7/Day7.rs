fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn concatenate(a: i64, b: i64) -> i64 {
    let mut shift = 1;
    while shift <= b {
        shift *= 10;
    }
    a * shift + b
}

// No operation makes the value smaller, so stop as soon as it passes the target
fn better_alternative(target: i64, values: &[i64], current: i64, extra_op: bool) -> bool {
    if current > target {
        return false;
    }
    if values.is_empty() {
        return current == target;
    }
    better_alternative(target, &values[1..], current + values[0], extra_op)
        || better_alternative(target, &values[1..], current * values[0], extra_op)
        || (extra_op && better_alternative(target, &values[1..], concatenate(current, values[0]), extra_op))
}

fn main() {
    let file_content = read_text();

    let mut part_1_res = 0;
    let mut part_2_res = 0;
    for line in file_content.lines() {
        let (target, vals) = line.split_once(": ").unwrap();
        let target: i64 = target.parse().unwrap();
        let vals: Vec<i64> = vals.split(' ').map(|num| num.parse().unwrap()).collect();
        if better_alternative(target, &vals[1..], vals[0], false) {
            part_1_res += target;
        }
        if better_alternative(target, &vals[1..], vals[0], true) {
            part_2_res += target;
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
