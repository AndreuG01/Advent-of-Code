import Foundation

func inputPath() -> String {
    return CommandLine.arguments[1]
}

func readRaw() -> String {
    return try! String(contentsOfFile: inputPath(), encoding: .utf8)
}

func readText() -> String {
    return readRaw().trimmingCharacters(in: .whitespacesAndNewlines)
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func words(_ line: String, _ separator: Character = " ") -> [String] {
    return line.split(separator: separator).map(String.init)
}

struct Cube: Hashable {
    let x: Int
    let y: Int
    let z: Int

    func neighbors() -> [Cube] {
        return [
            Cube(x: x + 1, y: y, z: z), Cube(x: x - 1, y: y, z: z), Cube(x: x, y: y + 1, z: z),
            Cube(x: x, y: y - 1, z: z), Cube(x: x, y: y, z: z + 1), Cube(x: x, y: y, z: z - 1),
        ]
    }
}

var cubes: Set<Cube> = []
for line in readLines() {
    let nums = words(line, ",").map { Int($0)! }
    cubes.insert(Cube(x: nums[0], y: nums[1], z: nums[2]))
}

var part1Res = 0
for cube in cubes {
    part1Res += cube.neighbors().filter { !cubes.contains($0) }.count
}

// Part 2: flood the air from outside the droplet, counting each time the water touches lava
let lowest = cubes.map { min($0.x, $0.y, $0.z) }.min()! - 1
let highest = cubes.map { max($0.x, $0.y, $0.z) }.max()! + 1
var part2Res = 0
let start = Cube(x: lowest, y: lowest, z: lowest)
var water: Set<Cube> = [start]
var pending = [start]
while let current = pending.popLast() {
    for side in current.neighbors() {
        if min(side.x, side.y, side.z) < lowest || max(side.x, side.y, side.z) > highest { continue }
        if cubes.contains(side) {
            part2Res += 1
        } else if !water.contains(side) {
            water.insert(side)
            pending.append(side)
        }
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
