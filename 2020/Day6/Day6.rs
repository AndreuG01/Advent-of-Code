use std::env;
use std::fs;

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    for group in file_content.trim().split("\n\n") {
        // One bit per question: union for anyone, intersection for everyone
        let people: Vec<u32> = group
            .lines()
            .map(|person| person.bytes().fold(0, |bits, c| bits | 1 << (c - b'a')))
            .collect();
        let anyone = people.iter().fold(0, |res, &person| res | person);
        let everyone = people.iter().fold(u32::MAX, |res, &person| res & person);
        part_1_res += anyone.count_ones();
        part_2_res += everyone.count_ones();
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
