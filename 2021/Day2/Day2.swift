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

var horizontalCount = 0
var verticalCount = 0

var horizontalCount2 = 0
var verticalCount2 = 0
var aim = 0

for line in readLines() {
    let parts = words(line)
    let number = Int(parts[1])!
    switch parts[0] {
    case "forward":
        horizontalCount += number
        horizontalCount2 += number
        verticalCount2 += number * aim
    case "down":
        verticalCount += number
        aim += number
    default:
        verticalCount -= number
        aim -= number
    }
}

let part1Res = horizontalCount * verticalCount
let part2Res = horizontalCount2 * verticalCount2

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
