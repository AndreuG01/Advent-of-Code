fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Every integer in the text, with its sign
fn find_numbers(text: &str) -> Vec<i64> {
    let chars: Vec<char> = text.chars().collect();
    let mut numbers = vec![];
    let mut i = 0;
    while i < chars.len() {
        let negative = chars[i] == '-' && i + 1 < chars.len() && chars[i + 1].is_ascii_digit();
        if negative || chars[i].is_ascii_digit() {
            let start = i;
            i += 1;
            while i < chars.len() && chars[i].is_ascii_digit() {
                i += 1;
            }
            numbers.push(chars[start..i].iter().collect::<String>().parse().unwrap());
        } else {
            i += 1;
        }
    }
    numbers
}

#[derive(Clone, Copy)]
struct Cuboid {
    x1: i64,
    x2: i64,
    y1: i64,
    y2: i64,
    z1: i64,
    z2: i64,
    sign: i64,
}

impl Cuboid {
    fn volume(&self) -> i64 {
        self.sign * (self.x2 - self.x1 + 1) * (self.y2 - self.y1 + 1) * (self.z2 - self.z1 + 1)
    }

    fn is_small(&self) -> bool {
        self.x1 >= -50 && self.x2 <= 50 && self.y1 >= -50 && self.y2 <= 50 && self.z1 >= -50 && self.z2 <= 50
    }

    // The overlap with other, with the opposite sign of this one, if they touch
    fn overlap(&self, other: &Cuboid) -> Option<Cuboid> {
        let common = Cuboid {
            x1: self.x1.max(other.x1),
            x2: self.x2.min(other.x2),
            y1: self.y1.max(other.y1),
            y2: self.y2.min(other.y2),
            z1: self.z1.max(other.z1),
            z2: self.z2.min(other.z2),
            sign: -self.sign,
        };
        if common.x1 > common.x2 || common.y1 > common.y2 || common.z1 > common.z2 {
            return None;
        }
        Some(common)
    }
}

fn reboot(file_content: &str, only_small: bool) -> i64 {
    // Every step cancels what it overlaps by adding the overlap with the opposite sign.
    // The cubes that are on is then the sum of all the signed volumes.
    let mut cuboids: Vec<Cuboid> = vec![];
    for line in file_content.lines() {
        let n = find_numbers(line);
        let step = Cuboid { x1: n[0], x2: n[1], y1: n[2], y2: n[3], z1: n[4], z2: n[5], sign: 1 };
        if only_small && !step.is_small() {
            continue;
        }

        let mut added: Vec<Cuboid> = cuboids.iter().filter_map(|cuboid| cuboid.overlap(&step)).collect();
        if line.starts_with("on") {
            added.push(step);
        }
        cuboids.extend(added);
    }

    cuboids.iter().map(|cuboid| cuboid.volume()).sum()
}

fn main() {
    let file_content = read_text();

    let part_1_res = reboot(&file_content, true);
    let part_2_res = reboot(&file_content, false);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
