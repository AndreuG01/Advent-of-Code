fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

// Free cells are -1, the rest hold the id of their file
fn checksum(disk: &[i64]) -> i64 {
    disk.iter().enumerate().filter(|(_, &id)| id != -1).map(|(i, &id)| i as i64 * id).sum()
}

fn part_1(mut disk: Vec<i64>) -> i64 {
    let mut left = 0;
    let mut right = disk.len() - 1;
    loop {
        while left < disk.len() && disk[left] != -1 {
            left += 1;
        }
        while right > 0 && disk[right] == -1 {
            right -= 1;
        }
        if left >= right {
            break;
        }
        disk.swap(left, right);
    }
    checksum(&disk)
}

fn part_2(mut disk: Vec<i64>, mut slots_available: Vec<[usize; 2]>, nums_available: &[[usize; 2]]) -> i64 {
    for &curr_num in nums_available.iter().rev() {
        for j in 0..slots_available.len() {
            let curr_slot = slots_available[j];
            if curr_slot == [0, 0] {
                continue;
            }
            if curr_num[0] <= curr_slot[0] {
                break;
            }
            if curr_num[1] <= curr_slot[1] {
                let add_num = disk[curr_num[0]];
                for tmp in 0..curr_num[1] {
                    disk[curr_slot[0] + tmp] = add_num;
                    disk[curr_num[0] + tmp] = -1;
                }
                if curr_num[1] == curr_slot[1] {
                    slots_available[j] = [0, 0];
                } else {
                    slots_available[j][0] += curr_num[1];
                    slots_available[j][1] -= curr_num[1];
                    slots_available.push(curr_num);
                }
                break;
            }
        }
    }
    checksum(&disk)
}

fn main() {
    let file_content = read_text();

    let mut disk: Vec<i64> = vec![];
    let mut slots_available = vec![]; // [start, length]
    let mut nums_available = vec![];
    for (i, char) in file_content.bytes().enumerate() {
        let length = (char - b'0') as usize;
        if length == 0 {
            continue;
        }
        if i % 2 == 0 {
            nums_available.push([disk.len(), length]);
        } else {
            slots_available.push([disk.len(), length]);
        }
        let id = if i % 2 == 0 { (i / 2) as i64 } else { -1 };
        disk.extend(std::iter::repeat(id).take(length));
    }

    println!("Part 1 res: {}", part_1(disk.clone()));
    println!("Part 2 res: {}", part_2(disk, slots_available, &nums_available));
}
