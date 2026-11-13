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

let WIDTH = 1000

// Drops one unit of sand from 500,0. Returns where it stops.
func dropSand(_ blocked: [[Bool]], _ maxY: Int) -> (x: Int, y: Int) {
    var x = 500
    var y = 0
    while y < maxY {
        if !blocked[y + 1][x] {
            y += 1
        } else if !blocked[y + 1][x - 1] {
            y += 1
            x -= 1
        } else if !blocked[y + 1][x + 1] {
            y += 1
            x += 1
        } else {
            break
        }
    }
    return (x, y)
}

let fileContent = readLines()

var paths: [[(x: Int, y: Int)]] = []
var lowest = 0
for line in fileContent {
    let path = line.components(separatedBy: " -> ").map { point -> (x: Int, y: Int) in
        let parts = words(point, ",")
        return (Int(parts[0])!, Int(parts[1])!)
    }
    lowest = max(lowest, path.map { $0.y }.max()!)
    paths.append(path)
}

// The floor of part 2 is at lowest + 2, so sand can stop at lowest + 1
let maxY = lowest + 1
var rocks = [[Bool]](repeating: [Bool](repeating: false, count: WIDTH), count: maxY + 2)
for path in paths {
    for i in 0..<(path.count - 1) {
        for x in min(path[i].x, path[i + 1].x)...max(path[i].x, path[i + 1].x) {
            for y in min(path[i].y, path[i + 1].y)...max(path[i].y, path[i + 1].y) {
                rocks[y][x] = true
            }
        }
    }
}

// Part 1 ends with the first sand passing every rock
var blocked = rocks
var part1Res = 0
while true {
    let sand = dropSand(blocked, maxY)
    if sand.y >= maxY { break }
    blocked[sand.y][sand.x] = true
    part1Res += 1
}

blocked = rocks
var part2Res = 0
while true {
    let sand = dropSand(blocked, maxY)
    blocked[sand.y][sand.x] = true
    part2Res += 1
    if sand.x == 500 && sand.y == 0 { break }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
