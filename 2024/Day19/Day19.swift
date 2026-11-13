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

let fileContent = readLines()

let patterns = words(fileContent[0], ",").map { Array($0.trimmingCharacters(in: .whitespaces).utf8) }

func matches(_ design: [UInt8], _ start: Int, _ pattern: [UInt8]) -> Bool {
    if start + pattern.count > design.count { return false }
    for i in 0..<pattern.count where design[start + i] != pattern[i] { return false }
    return true
}

var part1Res = 0
var part2Res = 0
for line in fileContent[2...] {
    let design = Array(line.utf8)
    // ways[i] counts the arrangements of the design from position i on. Every
    // arrangement starts with some towel that matches the beginning, followed
    // by any arrangement of what is left.
    var ways = Array(repeating: 0, count: design.count + 1)
    ways[design.count] = 1
    for i in stride(from: design.count - 1, through: 0, by: -1) {
        for pattern in patterns where matches(design, i, pattern) {
            ways[i] += ways[i + pattern.count]
        }
    }
    if ways[0] > 0 { part1Res += 1 }
    part2Res += ways[0]
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
