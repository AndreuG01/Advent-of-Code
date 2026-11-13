use std::env;
use std::fs;

fn play(cups: &[usize], moves: usize) -> Vec<usize> {
    // next_cup[c] = the cup clockwise of c, so moving cups is only changing three links
    let total = cups.len();
    let mut next_cup = vec![0; total + 1];
    for i in 0..total {
        next_cup[cups[i]] = cups[(i + 1) % total];
    }

    let mut current = cups[0];
    for _ in 0..moves {
        let first = next_cup[current];
        let second = next_cup[first];
        let third = next_cup[second];

        let mut destination = if current > 1 { current - 1 } else { total };
        while destination == first || destination == second || destination == third {
            destination = if destination > 1 { destination - 1 } else { total };
        }

        next_cup[current] = next_cup[third];
        next_cup[third] = next_cup[destination];
        next_cup[destination] = first;
        current = next_cup[current];
    }
    next_cup
}

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();
    let labels: Vec<usize> = file_content.trim().bytes().map(|c| (c - b'0') as usize).collect();

    let next_cup = play(&labels, 100);
    let mut part_1_res = String::new();
    let mut cup = next_cup[1];
    while cup != 1 {
        part_1_res += &cup.to_string();
        cup = next_cup[cup];
    }

    // Part 2: the same game with many more cups
    let mut cups = labels.clone();
    cups.extend(labels.iter().max().unwrap() + 1..=1000000);
    let next_cup = play(&cups, 10000000);
    let part_2_res = next_cup[1] * next_cup[next_cup[1]];

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
