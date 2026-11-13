use std::cmp::Ordering;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

#[derive(Clone)]
enum Packet {
    Number(i32),
    List(Vec<Packet>),
}

fn parse(s: &[u8], i: &mut usize) -> Packet {
    if s[*i] == b'[' {
        let mut items = vec![];
        *i += 1;
        while s[*i] != b']' {
            if s[*i] == b',' {
                *i += 1;
            } else {
                items.push(parse(s, i));
            }
        }
        *i += 1;
        Packet::List(items)
    } else {
        let mut number = 0;
        while s[*i].is_ascii_digit() {
            number = number * 10 + (s[*i] - b'0') as i32;
            *i += 1;
        }
        Packet::Number(number)
    }
}

fn parse_line(line: &str) -> Packet {
    parse(line.as_bytes(), &mut 0)
}

fn compare(a: &Packet, b: &Packet) -> Ordering {
    match (a, b) {
        (Packet::Number(x), Packet::Number(y)) => x.cmp(y),
        (Packet::Number(_), Packet::List(_)) => compare(&Packet::List(vec![a.clone()]), b),
        (Packet::List(_), Packet::Number(_)) => compare(a, &Packet::List(vec![b.clone()])),
        (Packet::List(x), Packet::List(y)) => {
            for (item_a, item_b) in x.iter().zip(y) {
                let res = compare(item_a, item_b);
                if res != Ordering::Equal {
                    return res;
                }
            }
            x.len().cmp(&y.len())
        }
    }
}

fn main() {
    let file_content = read_text();

    let packets: Vec<Packet> = file_content.lines().filter(|line| !line.is_empty()).map(parse_line).collect();

    let mut part_1_res = 0;
    for (i, pair) in packets.chunks(2).enumerate() {
        if compare(&pair[0], &pair[1]) == Ordering::Less {
            part_1_res += i + 1;
        }
    }

    // No need to sort: a divider's position is how many packets go before it
    let divider_1 = parse_line("[[2]]");
    let divider_2 = parse_line("[[6]]");
    let position_1 = 1 + packets.iter().filter(|packet| compare(packet, &divider_1) == Ordering::Less).count();
    let position_2 = 2 + packets.iter().filter(|packet| compare(packet, &divider_2) == Ordering::Less).count();
    let part_2_res = position_1 * position_2;

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
