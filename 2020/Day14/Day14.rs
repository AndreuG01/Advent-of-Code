use std::collections::HashMap;
use std::env;
use std::fs;

fn mask_value(mask: &str, x_becomes: char) -> u64 {
    u64::from_str_radix(&mask.replace('X', &x_becomes.to_string()), 2).unwrap()
}

fn floating_addresses(address: u64, mask: &str) -> Vec<u64> {
    // The 1s of the mask set bits and each X doubles the addresses
    let mut addresses = vec![address | mask_value(mask, '0')];
    for (i, c) in mask.chars().enumerate() {
        if c == 'X' {
            let bit = 1u64 << (mask.len() - 1 - i);
            let mut new_addresses: Vec<u64> = addresses.iter().map(|val| val & !bit).collect();
            new_addresses.extend(addresses.iter().map(|val| val | bit));
            addresses = new_addresses;
        }
    }
    addresses
}

fn main() {
    let path = env::args().nth(1).unwrap();
    let file_content = fs::read_to_string(path).unwrap();

    let mut memory: HashMap<u64, u64> = HashMap::new();
    let mut memory_2: HashMap<u64, u64> = HashMap::new();
    let mut mask = "";

    for line in file_content.lines() {
        let (left, right) = line.split_once(" = ").unwrap();
        if left == "mask" {
            mask = right;
        } else {
            let address: u64 = left[4..left.len() - 1].parse().unwrap();
            let value: u64 = right.parse().unwrap();
            // The 1s of the mask set bits, the 0s clear them
            memory.insert(address, (value | mask_value(mask, '0')) & mask_value(mask, '1'));
            // Part 2: the mask now changes where the values go
            for floating in floating_addresses(address, mask) {
                memory_2.insert(floating, value);
            }
        }
    }

    println!("Part 1 res: {}", memory.values().sum::<u64>());
    println!("Part 2 res: {}", memory_2.values().sum::<u64>());
}
