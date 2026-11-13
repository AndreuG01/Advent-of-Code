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

let fileContent = readLines()

var part1Res = 0
var part2Res = 0

for line in fileContent {
    let nums = line.split(whereSeparator: { $0 == "-" || $0 == "," }).map { Int($0)! }
    let a1 = nums[0], a2 = nums[1], b1 = nums[2], b2 = nums[3]
    if (b1 >= a1 && b2 <= a2) || (a1 >= b1 && a2 <= b2) { part1Res += 1 }
    if !(a2 < b1 || a1 > b2) { part2Res += 1 }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
