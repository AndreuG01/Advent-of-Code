use std::collections::HashMap;

fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

struct Directory {
    parent: usize,
    dirs: HashMap<String, usize>, // Names repeat in different places of the tree, so only look among the children
    files: i64,
}

fn size_files_dir(all: &[Directory], dir: usize, all_sizes: &mut Vec<i64>) -> i64 {
    let mut res = all[dir].files;
    for child in all[dir].dirs.values() {
        res += size_files_dir(all, *child, all_sizes);
    }
    all_sizes.push(res);
    res
}

fn main() {
    let file_content = read_text();

    // The directories live in a list, and refer to each other by their position in it
    let mut all = vec![Directory { parent: 0, dirs: HashMap::new(), files: 0 }];
    let mut curr_dir = 0;

    for line in file_content.lines() {
        let parts: Vec<&str> = line.split(' ').collect();
        if parts[0] == "$" {
            if parts[1] == "cd" {
                curr_dir = match parts[2] {
                    "/" => 0,
                    ".." => all[curr_dir].parent,
                    name => all[curr_dir].dirs[name],
                };
            }
        } else if parts[0] == "dir" {
            let new_dir = all.len();
            all.push(Directory { parent: curr_dir, dirs: HashMap::new(), files: 0 });
            all[curr_dir].dirs.insert(parts[1].to_string(), new_dir);
        } else {
            all[curr_dir].files += parts[0].parse::<i64>().unwrap();
        }
    }

    let mut all_sizes = vec![];
    let used = size_files_dir(&all, 0, &mut all_sizes);

    let part_1_res: i64 = all_sizes.iter().filter(|size| **size <= 100000).sum();

    // The disk has 70000000, and the update needs 30000000 free
    let to_free = 30000000 - (70000000 - used);
    let part_2_res = all_sizes.iter().filter(|size| **size >= to_free).min().unwrap();

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
