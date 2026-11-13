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

func valueAfterZero(_ steps: Int) -> Int {
    // 0 never moves from the front, so only inserts at position 1 matter
    // and the buffer itself is not needed
    var position = 0
    var result = 0
    for value in 1...50_000_000 {
        position = (position + steps) % value + 1
        if position == 1 {
            result = value
        }
    }
    return result
}

let steps = Int(readText())!

var buffer = [0]
var position = 0
for value in 1..<2018 {
    position = (position + steps) % buffer.count + 1
    buffer.insert(value, at: position)
}

let part1Res = buffer[(position + 1) % buffer.count]
let part2Res = valueAfterZero(steps)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
