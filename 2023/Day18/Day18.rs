// Shoelace formula for the area inside the path, and Pick's theorem to add the
// outer half of the trench
fn lagoon_size(plan: &[(char, i64)]) -> i64 {
    let (mut row, mut col, mut area, mut perimeter) = (0, 0, 0, 0);
    for (direction, meters) in plan {
        let (row_dir, col_dir) = match direction {
            'R' => (0, 1),
            'D' => (1, 0),
            'L' => (0, -1),
            _ => (-1, 0),
        };
        let new_row = row + row_dir * meters;
        let new_col = col + col_dir * meters;
        area += row * new_col - new_row * col;
        perimeter += meters;
        row = new_row;
        col = new_col;
    }
    area.abs() / 2 + perimeter / 2 + 1
}

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let file_content = std::fs::read_to_string(path).unwrap();

    let mut plan = vec![];
    let mut hex_plan = vec![];
    for line in file_content.lines() {
        let words: Vec<&str> = line.split(' ').collect();
        plan.push((words[0].chars().next().unwrap(), words[1].parse().unwrap()));

        // Part 2: (#70c710) means 0x70c71 meters in direction 0
        let color = words[2];
        let direction = "RDLU".as_bytes()[(color.as_bytes()[7] - b'0') as usize] as char;
        hex_plan.push((direction, i64::from_str_radix(&color[2..7], 16).unwrap()));
    }

    println!("Part 1 res: {}", lagoon_size(&plan));
    println!("Part 2 res: {}", lagoon_size(&hex_plan));
}
