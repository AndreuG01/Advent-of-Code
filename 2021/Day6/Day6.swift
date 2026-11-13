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

let numbers = words(readText(), ",").map { Int($0)! }

// Fish with the same timer behave the same, so only count how many there are
var fishPerTimer = (0..<9).map { timer in numbers.filter { $0 == timer }.count }

var part1Res = 0

for day in 0..<256 {
    let newFish = fishPerTimer.removeFirst()
    fishPerTimer[6] += newFish
    fishPerTimer.append(newFish)
    if day == 79 { part1Res = fishPerTimer.reduce(0, +) }
}

let part2Res = fishPerTimer.reduce(0, +)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
