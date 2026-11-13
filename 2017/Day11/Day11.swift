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

func distance(_ q: Int, _ r: Int) -> Int {
    return (abs(q) + abs(r) + abs(q + r)) / 2
}

// Axial coordinates for a hex grid
let moves = ["n": (0, -1), "ne": (1, -1), "se": (1, 0), "s": (0, 1), "sw": (-1, 1), "nw": (-1, 0)]

var part2Res = 0

var q = 0
var r = 0
for step in words(readText(), ",") {
    let (dq, dr) = moves[step]!
    q += dq
    r += dr
    part2Res = max(part2Res, distance(q, r))
}

let part1Res = distance(q, r)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
