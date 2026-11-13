fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn dragon(start: &str, length: usize) -> Vec<u8> {
    let mut data = start.as_bytes().to_vec();
    while data.len() < length {
        let flipped: Vec<u8> = data.iter().rev().map(|&c| if c == b'0' { b'1' } else { b'0' }).collect();
        data.push(b'0');
        data.extend(flipped);
    }
    data.truncate(length);
    data
}

fn checksum(data: &[u8]) -> String {
    // Each round halves the length until it's odd, so a checksum character comes
    // from a chunk of size 2^rounds: it's 1 when the chunk has an even number of 1s
    let mut chunk = 1;
    while (data.len() / chunk) % 2 == 0 {
        chunk *= 2;
    }

    data.chunks(chunk)
        .map(|part| if part.iter().filter(|&&c| c == b'1').count() % 2 == 0 { '1' } else { '0' })
        .collect()
}

fn main() {
    let file_content = read_text();

    // The example fills a smaller disk
    let disk = if input_path().contains("example") { 20 } else { 272 };

    println!("Part 1 res: {}", checksum(&dragon(&file_content, disk)));
    println!("Part 2 res: {}", checksum(&dragon(&file_content, 35651584)));
}
