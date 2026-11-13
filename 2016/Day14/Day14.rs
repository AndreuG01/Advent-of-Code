fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Rust has no MD5 in its standard library, so here is a small one
fn md5(message: &[u8], k: &[u32; 64]) -> [u8; 16] {
    const S: [u32; 64] = [
        7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22,
        5, 9, 14, 20, 5, 9, 14, 20, 5, 9, 14, 20, 5, 9, 14, 20,
        4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23,
        6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21,
    ];

    let mut data = message.to_vec();
    let bit_length = (message.len() as u64) * 8;
    data.push(0x80);
    while data.len() % 64 != 56 {
        data.push(0);
    }
    data.extend_from_slice(&bit_length.to_le_bytes());

    let (mut a0, mut b0, mut c0, mut d0) = (0x67452301u32, 0xefcdab89u32, 0x98badcfeu32, 0x10325476u32);
    for chunk in data.chunks(64) {
        let m: Vec<u32> = chunk.chunks(4).map(|word| u32::from_le_bytes(word.try_into().unwrap())).collect();
        let (mut a, mut b, mut c, mut d) = (a0, b0, c0, d0);
        for i in 0..64 {
            let (f, g) = if i < 16 {
                ((b & c) | (!b & d), i)
            } else if i < 32 {
                ((d & b) | (!d & c), (5 * i + 1) % 16)
            } else if i < 48 {
                (b ^ c ^ d, (3 * i + 5) % 16)
            } else {
                (c ^ (b | !d), (7 * i) % 16)
            };
            let f = f.wrapping_add(a).wrapping_add(k[i]).wrapping_add(m[g]);
            a = d;
            d = c;
            c = b;
            b = b.wrapping_add(f.rotate_left(S[i]));
        }
        a0 = a0.wrapping_add(a);
        b0 = b0.wrapping_add(b);
        c0 = c0.wrapping_add(c);
        d0 = d0.wrapping_add(d);
    }

    let mut digest = [0u8; 16];
    digest[0..4].copy_from_slice(&a0.to_le_bytes());
    digest[4..8].copy_from_slice(&b0.to_le_bytes());
    digest[8..12].copy_from_slice(&c0.to_le_bytes());
    digest[12..16].copy_from_slice(&d0.to_le_bytes());
    digest
}

fn md5_table() -> [u32; 64] {
    let mut k = [0u32; 64];
    for i in 0..64 {
        k[i] = (((i + 1) as f64).sin().abs() * 4294967296.0) as u32;
    }
    k
}

fn to_hex(digest: &[u8; 16]) -> Vec<u8> {
    let hex = b"0123456789abcdef";
    let mut res = Vec::with_capacity(32);
    for byte in digest {
        res.push(hex[(byte >> 4) as usize]);
        res.push(hex[(byte & 15) as usize]);
    }
    res
}

fn hash_at(hashes: &mut Vec<Vec<u8>>, index: usize, salt: &str, stretch: usize, k: &[u32; 64]) {
    while hashes.len() <= index {
        let mut digest = to_hex(&md5(format!("{}{}", salt, hashes.len()).as_bytes(), k));
        for _ in 0..stretch {
            digest = to_hex(&md5(&digest, k));
        }
        hashes.push(digest);
    }
}

fn find_64th_key(salt: &str, stretch: usize, k: &[u32; 64]) -> usize {
    let mut hashes = vec![]; // each hash is needed by the next 1000 indices, so keep them

    let mut keys = 0;
    let mut index = 0;
    loop {
        hash_at(&mut hashes, index + 1000, salt, stretch, k);
        // Only the first triplet counts
        if let Some(triplet) = hashes[index].windows(3).find(|w| w[0] == w[1] && w[1] == w[2]) {
            let letter = triplet[0];
            let has_five = |hash: &Vec<u8>| hash.windows(5).any(|w| w.iter().all(|&c| c == letter));
            if hashes[index + 1..=index + 1000].iter().any(has_five) {
                keys += 1;
                if keys == 64 {
                    return index;
                }
            }
        }
        index += 1;
    }
}

fn main() {
    let file_content = read_text();
    let k = md5_table();

    println!("Part 1 res: {}", find_64th_key(&file_content, 0, &k));
    println!("Part 2 res: {}", find_64th_key(&file_content, 2016, &k));
}
