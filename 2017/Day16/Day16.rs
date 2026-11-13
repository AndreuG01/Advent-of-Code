fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn dance(moves: &[&str], mut programs: Vec<char>) -> Vec<char> {
    for dance_move in moves {
        let (kind, rest) = dance_move.split_at(1);
        if kind == "s" {
            programs.rotate_right(rest.parse().unwrap());
        } else if kind == "x" {
            let (a, b) = rest.split_once('/').unwrap();
            programs.swap(a.parse().unwrap(), b.parse().unwrap());
        } else {
            let (a, b) = rest.split_once('/').unwrap();
            let find = |name: &str| programs.iter().position(|&c| c.to_string() == name).unwrap();
            let (a, b) = (find(a), find(b));
            programs.swap(a, b);
        }
    }
    programs
}

fn main() {
    let file_content = read_text();
    let moves: Vec<&str> = file_content.split(',').collect();

    // The example dances with five programs instead of sixteen
    let size = if input_path().contains("example") { 5 } else { 16 };
    let start: Vec<char> = (0..size).map(|i| (b'a' + i) as char).collect();

    let part_1_res: String = dance(&moves, start.clone()).iter().collect();

    // The dance repeats after a few rounds, so a billion dances need only the remainder
    let mut orders: Vec<Vec<char>> = vec![];
    let mut programs = start;
    while !orders.contains(&programs) {
        orders.push(programs.clone());
        programs = dance(&moves, programs);
    }
    let part_2_res: String = orders[1_000_000_000 % orders.len()].iter().collect();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
