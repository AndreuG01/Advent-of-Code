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

var part2Res = 0

// The example uses a smaller range of addresses
let maxIp = inputPath().contains("example") ? 9 : 4294967295

let ranges = fileContent.map { words($0, "-").map { Int($0)! } }.sorted { ($0[0], $0[1]) < ($1[0], $1[1]) }

var lowest: Int? = nil
var nextFree = 0  // lowest address not blocked by the ranges seen so far
for range in ranges {
    if range[0] > nextFree {
        if lowest == nil {
            lowest = nextFree
        }
        part2Res += range[0] - nextFree
    }
    nextFree = max(nextFree, range[1] + 1)
}

part2Res += max(0, maxIp + 1 - nextFree)
let part1Res = lowest ?? nextFree

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
