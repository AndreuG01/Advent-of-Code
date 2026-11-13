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

func isValid1(_ nums: [Int]) -> Bool {
    let differences = (1..<nums.count).map { nums[$0] - nums[$0 - 1] }
    // Valid if all increasing or decreasing, that is, all differences are positive or negative
    if !(differences.allSatisfy { $0 > 0 } || differences.allSatisfy { $0 < 0 }) { return false }
    return differences.allSatisfy { abs($0) >= 1 && abs($0) <= 3 }
}

func isValid2(_ nums: [Int]) -> Bool {
    for i in 0..<nums.count {
        var tmp = nums
        tmp.remove(at: i)
        if isValid1(tmp) { return true }
    }
    return false
}

let fileContent = readLines()

var part1Res = 0
var part2Res = 0
for line in fileContent {
    let lineNums = words(line).map { Int($0)! }
    if isValid1(lineNums) { part1Res += 1 }
    if isValid2(lineNums) { part2Res += 1 }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
