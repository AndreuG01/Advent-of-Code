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

func concatenate(_ a: Int, _ b: Int) -> Int {
    var shift = 1
    while shift <= b { shift *= 10 }
    return a * shift + b
}

// No operation makes the value smaller, so stop as soon as it passes the target
func betterAlternative(_ target: Int, _ values: [Int], _ idx: Int, _ current: Int, _ extraOp: Bool) -> Bool {
    if current > target { return false }
    if idx == values.count { return current == target }
    if betterAlternative(target, values, idx + 1, current + values[idx], extraOp) { return true }
    if betterAlternative(target, values, idx + 1, current * values[idx], extraOp) { return true }
    if extraOp && betterAlternative(target, values, idx + 1, concatenate(current, values[idx]), extraOp) { return true }
    return false
}

let fileContent = readLines()

var part1Res = 0
var part2Res = 0
for line in fileContent {
    let parts = words(line, ":")
    let target = Int(parts[0])!
    let vals = words(parts[1]).map { Int($0)! }
    if betterAlternative(target, vals, 1, vals[0], false) { part1Res += target }
    if betterAlternative(target, vals, 1, vals[0], true) { part2Res += target }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
