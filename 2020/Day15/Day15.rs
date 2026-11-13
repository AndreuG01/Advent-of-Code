use std::env;
use std::fs;

fn number_spoken(numbers: &[usize], turns: usize) -> usize {
    // last_turn[n] = the last turn n was spoken, without the most recent number.
    // A number can't be higher than the turns, so a vector is faster than a map
    let size = turns.max(numbers.iter().max().unwrap() + 1);
    let mut last_turn = vec![0; size];
    for (i, &val) in numbers[..numbers.len() - 1].iter().enumerate() {
        last_turn[val] = i + 1;
    }
    let mut last = numbers[numbers.len() - 1];
    for turn in numbers.len()..turns {
        let spoken = if last_turn[last] != 0 { turn - last_turn[last] } else { 0 };
        last_turn[last] = turn;
        last = spoken;
    }
    last
}

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();
    let numbers: Vec<usize> = file_content.trim().split(',').map(|val| val.parse().unwrap()).collect();

    println!("Part 1 res: {}", number_spoken(&numbers, 2020));
    println!("Part 2 res: {}", number_spoken(&numbers, 30000000));
}
