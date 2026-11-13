fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn shuffle(file_content: &str, size: i128) -> (i128, i128) {
    // A shuffle moves the card at position p to (a * p + b) % size
    let (mut a, mut b): (i128, i128) = (1, 0);
    for line in file_content.lines() {
        if line == "deal into new stack" {
            a = -a;
            b = -b - 1;
        } else {
            let value: i128 = line.split(' ').last().unwrap().parse().unwrap();
            if line.starts_with("cut") {
                b -= value;
            } else {
                a *= value;
                b *= value;
            }
        }
        a = a.rem_euclid(size);
        b = b.rem_euclid(size);
    }
    (a, b)
}

fn repeat(mut a: i128, mut b: i128, mut times: i128, size: i128) -> (i128, i128) {
    // Same as modular exponentiation: applying the shuffle to itself doubles it
    let (mut result_a, mut result_b) = (1, 0);
    while times > 0 {
        if times % 2 == 1 {
            result_a = result_a * a % size;
            result_b = (result_b * a + b) % size;
        }
        b = (a * b + b) % size;
        a = a * a % size;
        times /= 2;
    }
    (result_a, result_b)
}

fn power(mut base: i128, mut exponent: i128, size: i128) -> i128 {
    let mut result = 1;
    while exponent > 0 {
        if exponent % 2 == 1 {
            result = result * base % size;
        }
        base = base * base % size;
        exponent /= 2;
    }
    result
}

fn main() {
    let file_content = read_text();

    let size = 10007;
    let (a, b) = shuffle(&file_content, size);
    let part_1_res = (a * 2019 + b) % size;

    // Which card ends at position 2020: undo a * p + b. The size is prime
    let size = 119315717514047;
    let (a, b) = shuffle(&file_content, size);
    let (a, b) = repeat(a, b, 101741582076661, size);
    let part_2_res = (2020 - b).rem_euclid(size) * power(a, size - 2, size) % size;

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
