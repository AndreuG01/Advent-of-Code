fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Reads a number of 1 to 3 digits at position i, moving i past it
fn read_number(text: &[u8], i: &mut usize) -> Option<i64> {
    let mut digits = 0;
    let mut value = 0;
    while *i < text.len() && text[*i].is_ascii_digit() && digits < 3 {
        value = value * 10 + (text[*i] - b'0') as i64;
        digits += 1;
        *i += 1;
    }
    if digits > 0 { Some(value) } else { None }
}

// The two numbers of a mul(X,Y) instruction starting at position start
fn read_mul(text: &[u8], start: usize) -> Option<(i64, i64)> {
    let mut i = start + 4;
    let num_1 = read_number(text, &mut i)?;
    if text.get(i) != Some(&b',') {
        return None;
    }
    i += 1;
    let num_2 = read_number(text, &mut i)?;
    if text.get(i) != Some(&b')') {
        return None;
    }
    Some((num_1, num_2))
}

fn main() {
    let file_content = read_text();
    let text = file_content.as_bytes();

    let mut part_1_res = 0;
    let mut part_2_res = 0;
    let mut do_operation = true;

    for start in 0..text.len() {
        let rest = &text[start..];
        if rest.starts_with(b"do()") {
            do_operation = true;
        } else if rest.starts_with(b"don't()") {
            do_operation = false;
        } else if rest.starts_with(b"mul(") {
            if let Some((num_1, num_2)) = read_mul(text, start) {
                part_1_res += num_1 * num_2;
                if do_operation {
                    part_2_res += num_1 * num_2;
                }
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
