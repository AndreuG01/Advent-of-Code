import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

var hailstones: [[Int]] = []  // px, py, pz, vx, vy, vz
for line in readLines() {
    hailstones.append(line.split(whereSeparator: { $0 == "," || $0 == "@" || $0 == " " }).map { Int($0)! })
}

// From the rock's point of view it stands still and every hailstone flies straight
// at it. So, for the right velocity, all the hailstones cross at the same point in
// the x-y plane. Velocities are small, so try all of them
func throwPosition() -> Int {
    let limit = 500
    let first = hailstones[0], second = hailstones[1]
    let px1 = first[0], py1 = first[1], pz1 = first[2], vx1 = first[3], vy1 = first[4], vz1 = first[5]
    let px2 = second[0], py2 = second[1], pz2 = second[2], vx2 = second[3], vy2 = second[4], vz2 = second[5]
    for rockVx in -limit...limit {
        for rockVy in -limit...limit {
            let dx1 = vx1 - rockVx, dy1 = vy1 - rockVy
            let dx2 = vx2 - rockVx, dy2 = vy2 - rockVy
            let determinant = dx1 * dy2 - dy1 * dx2
            if determinant == 0 { continue }

            let numerator1 = (px2 - px1) * dy2 - (py2 - py1) * dx2
            let numerator2 = (px2 - px1) * dy1 - (py2 - py1) * dx1
            if numerator1 % determinant != 0 || numerator2 % determinant != 0 { continue }
            let time1 = numerator1 / determinant
            let time2 = numerator2 / determinant
            if time1 < 0 || time2 < 0 || time1 == time2 { continue }

            let x = px1 + time1 * dx1
            let y = py1 + time1 * dy1
            if hailstones.allSatisfy({ (x - $0[0]) * ($0[4] - rockVy) == (y - $0[1]) * ($0[3] - rockVx) }) {
                // Both hailstones are hit, which gives the velocity in z
                let rockVz = (pz1 + time1 * vz1 - pz2 - time2 * vz2) / (time1 - time2)
                let z = pz1 + time1 * (vz1 - rockVz)
                return x + y + z
            }
        }
    }
    return 0
}

// The example uses a smaller test area
let example = CommandLine.arguments[1].contains("example")
let areaMin = example ? 7.0 : 200000000000000.0
let areaMax = example ? 27.0 : 400000000000000.0

var part1Res = 0
for i in 0..<hailstones.count {
    for j in (i + 1)..<max(i + 1, hailstones.count) {
        let a = hailstones[i], b = hailstones[j]
        let determinant = a[3] * b[4] - a[4] * b[3]
        if determinant == 0 { continue }  // Parallel paths

        // Times at which each hailstone goes through the crossing point
        let time1 = Double((b[0] - a[0]) * b[4] - (b[1] - a[1]) * b[3]) / Double(determinant)
        let time2 = Double((b[0] - a[0]) * a[4] - (b[1] - a[1]) * a[3]) / Double(determinant)
        if time1 < 0 || time2 < 0 { continue }  // The crossing is in the past

        let x = Double(a[0]) + time1 * Double(a[3])
        let y = Double(a[1]) + time1 * Double(a[4])
        if areaMin <= x && x <= areaMax && areaMin <= y && y <= areaMax { part1Res += 1 }
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(throwPosition())")
