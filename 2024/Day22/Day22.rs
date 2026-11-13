fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

const PRUNE: i64 = 16777216;

fn next_secret(mut secret: i64) -> i64 {
    secret = (secret ^ (secret * 64)) % PRUNE;
    secret = (secret ^ (secret / 32)) % PRUNE;
    secret = (secret ^ (secret * 2048)) % PRUNE;
    secret
}

fn main() {
    let file_content = read_text();

    // The price is the last digit of each secret. For every buyer note the
    // price the first time each sequence of four changes appears (that is when
    // the monkey would sell), and add it to that sequence's total. Each change
    // is between -9 and 9, so a sequence fits in a number in base 19.
    let sequences = 19 * 19 * 19 * 19;
    let mut bananas = vec![0; sequences];
    let mut seen = vec![usize::MAX; sequences];

    let mut part_1_res = 0;
    for (buyer, line) in file_content.lines().enumerate() {
        let mut secret: i64 = line.parse().unwrap();
        let mut sequence = 0;
        for i in 1..=2000 {
            let next = next_secret(secret);
            let change = next % 10 - secret % 10;
            sequence = (sequence * 19 + (change + 9) as usize) % sequences;
            secret = next;
            if i >= 4 && seen[sequence] != buyer {
                seen[sequence] = buyer;
                bananas[sequence] += secret % 10;
            }
        }
        part_1_res += secret;
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", bananas.iter().max().unwrap());
}
