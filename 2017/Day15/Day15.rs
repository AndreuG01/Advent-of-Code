fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

const FACTOR_A: u64 = 16807;
const FACTOR_B: u64 = 48271;
const DIVISOR: u64 = 2147483647;
const LOW_BITS: u64 = 0xFFFF;

fn main() {
    let file_content = read_text();
    let starts: Vec<u64> =
        file_content.lines().map(|line| line.split_whitespace().last().unwrap().parse().unwrap()).collect();

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    let (mut a, mut b) = (starts[0], starts[1]);
    for _ in 0..40_000_000 {
        a = a * FACTOR_A % DIVISOR;
        b = b * FACTOR_B % DIVISOR;
        if a & LOW_BITS == b & LOW_BITS {
            part_1_res += 1;
        }
    }

    // Part 2: each generator only hands over multiples of 4 and 8
    (a, b) = (starts[0], starts[1]);
    for _ in 0..5_000_000 {
        a = a * FACTOR_A % DIVISOR;
        while a % 4 != 0 {
            a = a * FACTOR_A % DIVISOR;
        }
        b = b * FACTOR_B % DIVISOR;
        while b % 8 != 0 {
            b = b * FACTOR_B % DIVISOR;
        }
        if a & LOW_BITS == b & LOW_BITS {
            part_2_res += 1;
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
