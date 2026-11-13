use std::env;
use std::fs;

const MODULUS: i64 = 20201227;

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();
    let keys: Vec<i64> = file_content.lines().map(|line| line.parse().unwrap()).collect();
    let (card_key, door_key) = (keys[0], keys[1]);

    // The card's loop size is how many times 7 has to be transformed to get its key.
    // The door's key is transformed at the same time, so it ends as the encryption key
    let mut value = 1;
    let mut part_1_res = 1;
    while value != card_key {
        value = value * 7 % MODULUS;
        part_1_res = part_1_res * door_key % MODULUS;
    }
    let part_2_res = 0;

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
