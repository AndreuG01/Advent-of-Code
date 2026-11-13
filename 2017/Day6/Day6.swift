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

var banks = readText().split(whereSeparator: { $0 == " " || $0 == "\t" }).map { Int($0)! }

var part1Res = 0

// seen[configuration] = cycle in which it first appeared
var seen: [[Int]: Int] = [:]
while seen[banks] == nil {
    seen[banks] = part1Res
    let blocks = banks.max()!
    var position = banks.firstIndex(of: blocks)!  // the lowest bank on ties
    banks[position] = 0
    for _ in 0..<blocks {
        position = (position + 1) % banks.count
        banks[position] += 1
    }
    part1Res += 1
}
let part2Res = part1Res - seen[banks]!

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
