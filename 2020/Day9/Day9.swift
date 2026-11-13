import Foundation

func readText() -> String {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines)
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func words(_ line: String, _ separator: Character = " ") -> [String] {
    return line.split(separator: separator).map(String.init)
}

let numbers = readLines().map { Int($0)! }
let preamble = numbers.count < 100 ? 5 : 25  // the example uses a shorter preamble

func isSumOfTwo(_ target: Int, _ previous: ArraySlice<Int>) -> Bool {
    let seen = Set(previous)
    return previous.contains { target - $0 != $0 && seen.contains(target - $0) }
}

var part1Res = 0
var part2Res = 0

for i in preamble..<numbers.count {
    if !isSumOfTwo(numbers[i], numbers[(i - preamble)..<i]) {
        part1Res = numbers[i]
        break
    }
}

// Part 2: all numbers are positive, so a window that grows on the right
// when the sum is short and shrinks on the left when it is too big finds the range
var start = 0
var total = 0
for end in 0..<numbers.count {
    total += numbers[end]
    while total > part1Res {
        total -= numbers[start]
        start += 1
    }
    if total == part1Res && end > start {
        let window = numbers[start...end]
        part2Res = window.min()! + window.max()!
        break
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
