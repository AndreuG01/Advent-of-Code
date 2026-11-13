type Hailstone = [i64; 6]; // px, py, pz, vx, vy, vz

// From the rock's point of view it stands still and every hailstone flies straight
// at it. So, for the right velocity, all the hailstones cross at the same point in
// the x-y plane. Velocities are small, so try all of them
fn throw_position(hailstones: &[Hailstone]) -> i64 {
    let limit = 500;
    let [px1, py1, pz1, vx1, vy1, vz1] = hailstones[0];
    let [px2, py2, pz2, vx2, vy2, vz2] = hailstones[1];
    for rock_vx in -limit..=limit {
        for rock_vy in -limit..=limit {
            let (dx1, dy1) = (vx1 - rock_vx, vy1 - rock_vy);
            let (dx2, dy2) = (vx2 - rock_vx, vy2 - rock_vy);
            let determinant = dx1 * dy2 - dy1 * dx2;
            if determinant == 0 {
                continue;
            }

            let numerator_1 = (px2 - px1) * dy2 - (py2 - py1) * dx2;
            let numerator_2 = (px2 - px1) * dy1 - (py2 - py1) * dx1;
            if numerator_1 % determinant != 0 || numerator_2 % determinant != 0 {
                continue;
            }
            let time_1 = numerator_1 / determinant;
            let time_2 = numerator_2 / determinant;
            if time_1 < 0 || time_2 < 0 || time_1 == time_2 {
                continue;
            }

            let x = px1 + time_1 * dx1;
            let y = py1 + time_1 * dy1;
            if hailstones.iter().all(|stone| (x - stone[0]) * (stone[4] - rock_vy) == (y - stone[1]) * (stone[3] - rock_vx)) {
                // Both hailstones are hit, which gives the velocity in z
                let rock_vz = (pz1 + time_1 * vz1 - pz2 - time_2 * vz2) / (time_1 - time_2);
                let z = pz1 + time_1 * (vz1 - rock_vz);
                return x + y + z;
            }
        }
    }
    0
}

fn main() {
    let path = std::env::args().nth(1).unwrap();
    let file_content = std::fs::read_to_string(&path).unwrap();

    let mut hailstones: Vec<Hailstone> = vec![];
    for line in file_content.lines() {
        let nums: Vec<i64> = line.split(|c| c == ',' || c == '@').map(|num| num.trim().parse().unwrap()).collect();
        hailstones.push(nums.try_into().unwrap());
    }

    // The example uses a smaller test area
    let (area_min, area_max) = if path.contains("example") { (7.0, 27.0) } else { (200000000000000.0, 400000000000000.0) };

    let mut part_1_res = 0;
    for i in 0..hailstones.len() {
        for j in i + 1..hailstones.len() {
            let [px1, py1, _, vx1, vy1, _] = hailstones[i];
            let [px2, py2, _, vx2, vy2, _] = hailstones[j];

            let determinant = vx1 * vy2 - vy1 * vx2;
            if determinant == 0 {
                continue; // Parallel paths
            }

            // Times at which each hailstone goes through the crossing point
            let time_1 = ((px2 - px1) * vy2 - (py2 - py1) * vx2) as f64 / determinant as f64;
            let time_2 = ((px2 - px1) * vy1 - (py2 - py1) * vx1) as f64 / determinant as f64;
            if time_1 < 0.0 || time_2 < 0.0 {
                continue; // The crossing is in the past
            }

            let x = px1 as f64 + time_1 * vx1 as f64;
            let y = py1 as f64 + time_1 * vy1 as f64;
            if area_min <= x && x <= area_max && area_min <= y && y <= area_max {
                part_1_res += 1;
            }
        }
    }

    println!("Part 1 res: {}", part_1_res);
    println!("Part 2 res: {}", throw_position(&hailstones));
}
