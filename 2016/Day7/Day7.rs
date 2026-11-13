fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn has_abba(part: &str) -> bool {
    part.as_bytes().windows(4).any(|w| w[0] == w[3] && w[1] == w[2] && w[0] != w[1])
}

fn supports_tls(supernets: &[&str], hypernets: &[&str]) -> bool {
    supernets.iter().any(|part| has_abba(part)) && !hypernets.iter().any(|part| has_abba(part))
}

fn supports_ssl(supernets: &[&str], hypernets: &[&str]) -> bool {
    for part in supernets {
        for w in part.as_bytes().windows(3) {
            if w[0] == w[2] && w[0] != w[1] {
                let bab = String::from_utf8(vec![w[1], w[0], w[1]]).unwrap();
                if hypernets.iter().any(|hypernet| hypernet.contains(&bab)) {
                    return true;
                }
            }
        }
    }
    false
}

fn main() {
    let file_content = read_text();

    let mut part_1_res = 0;
    let mut part_2_res = 0;

    for line in file_content.lines() {
        // Splitting on the brackets leaves the hypernet sequences at the odd positions
        let parts: Vec<&str> = line.split(|c| c == '[' || c == ']').collect();
        let supernets: Vec<&str> = parts.iter().step_by(2).copied().collect();
        let hypernets: Vec<&str> = parts.iter().skip(1).step_by(2).copied().collect();
        if supports_tls(&supernets, &hypernets) {
            part_1_res += 1;
        }
        if supports_ssl(&supernets, &hypernets) {
            part_2_res += 1;
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
