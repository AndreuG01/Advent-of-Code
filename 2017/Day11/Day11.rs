fn input_path() -> String {
    std::env::args().nth(1).unwrap()
}

fn read_text() -> String {
    std::fs::read_to_string(input_path()).unwrap().trim_end().to_string()
}

fn distance(q: i32, r: i32) -> i32 {
    (q.abs() + r.abs() + (q + r).abs()) / 2
}

fn main() {
    let file_content = read_text();

    let mut part_2_res = 0;

    let (mut q, mut r) = (0, 0);
    for step in file_content.split(',') {
        // Axial coordinates for a hex grid
        let (dq, dr) = match step {
            "n" => (0, -1),
            "ne" => (1, -1),
            "se" => (1, 0),
            "s" => (0, 1),
            "sw" => (-1, 1),
            _ => (-1, 0),
        };
        q += dq;
        r += dr;
        part_2_res = part_2_res.max(distance(q, r));
    }
    let part_1_res = distance(q, r);

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", part_2_res);
}
