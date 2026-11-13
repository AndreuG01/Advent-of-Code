import Foundation

func inputPath() -> String {
    return CommandLine.arguments[1]
}

func readText() -> String {
    let text = try! String(contentsOfFile: inputPath(), encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines)
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func words(_ line: String, _ separator: Character = " ") -> [String] {
    return line.split(separator: separator).map(String.init)
}

struct Square: Hashable {
    let x: Int
    let y: Int
}

let target = Int(readText())!

var part1Res = 0
var part2Res = 0

// Square n is the last one of ring r when n = (2r + 1)^2
var ring = 0
while (2 * ring + 1) * (2 * ring + 1) < target {
    ring += 1
}

if ring > 0 {
    // Within a ring, the distance to the middle of a side repeats every 2r squares
    let ringSide = 2 * ring
    let offset = ((target - (2 * ring - 1) * (2 * ring - 1) - ring) % ringSide + ringSide) % ringSide
    part1Res = ring + min(offset, ringSide - offset)
}

// Walk the spiral: the side length grows by one every two turns
var values = [Square(x: 0, y: 0): 1]
var x = 0
var y = 0
var dx = 1
var dy = 0
var side = 1
while part2Res <= target {
    for _ in 0..<2 {
        for _ in 0..<side {
            x += dx
            y += dy
            var total = 0
            for i in -1...1 {
                for j in -1...1 {
                    total += values[Square(x: x + i, y: y + j)] ?? 0
                }
            }
            values[Square(x: x, y: y)] = total
            if total > target && part2Res <= target {
                part2Res = total
            }
        }
        (dx, dy) = (-dy, dx)
    }
    side += 1
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
