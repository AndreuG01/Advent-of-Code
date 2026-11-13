use std::collections::BTreeMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn favourite_minute(minutes: &[i32; 60]) -> i32 {
    let best = *minutes.iter().max().unwrap();
    minutes.iter().position(|&count| count == best).unwrap() as i32
}

fn main() {
    let file_content = read_text();
    // The timestamps sort as plain text, so sorting the lines puts them in order
    let mut lines: Vec<&str> = file_content.lines().collect();
    lines.sort();

    // asleep[guard][minute] = how many days the guard slept during that minute
    let mut asleep: BTreeMap<i32, [i32; 60]> = BTreeMap::new();
    let mut guard = 0;
    let mut fell_asleep = 0;
    for line in lines {
        let minute: usize = line[15..17].parse().unwrap();
        if line.contains("Guard") {
            let id = line.split('#').nth(1).unwrap().split(' ').next().unwrap();
            guard = id.parse().unwrap();
            asleep.entry(guard).or_insert([0; 60]);
        } else if line.contains("falls asleep") {
            fell_asleep = minute;
        } else {
            for m in fell_asleep..minute {
                asleep.get_mut(&guard).unwrap()[m] += 1;
            }
        }
    }

    // Strategy 1: the guard who sleeps the most, and their favourite minute
    let sleepiest = asleep.iter().rev().max_by_key(|(_, minutes)| minutes.iter().sum::<i32>()).unwrap();
    let part_1_res = sleepiest.0 * favourite_minute(sleepiest.1);

    // Strategy 2: the guard who sleeps the most on the same minute
    let steadiest = asleep.iter().rev().max_by_key(|(_, minutes)| *minutes.iter().max().unwrap()).unwrap();
    let part_2_res = steadiest.0 * favourite_minute(steadiest.1);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
