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

// Number of presses of each button, or (0, 0) if the prize can't be reached with whole presses
func solve(_ a1: Int, _ b1: Int, _ a2: Int, _ b2: Int, _ A: Int, _ B: Int) -> (Int, Int) {
    let top = b1 * B - b2 * A
    let bottom = b1 * a2 - b2 * a1
    if top % bottom != 0 { return (0, 0) }
    let x = top / bottom
    if (A - a1 * x) % b1 != 0 { return (0, 0) }
    return (x, (A - a1 * x) / b1)
}

// The two numbers of "Button A: X+94, Y+34" or "Prize: X=8400, Y=5400"
func readValues(_ line: String) -> (Int, Int) {
    let numbers = line.split { !$0.isNumber }.map { Int($0)! }
    return (numbers[0], numbers[1])
}

let fileContent = readLines()

var part1Res = 0
var part2Res = 0
for i in stride(from: 0, to: fileContent.count, by: 4) {
    let (a1, a2) = readValues(fileContent[i])
    let (b1, b2) = readValues(fileContent[i + 1])
    let (A, B) = readValues(fileContent[i + 2])

    let (x, y) = solve(a1, b1, a2, b2, A, B)
    part1Res += x * 3 + y
    let (newX, newY) = solve(a1, b1, a2, b2, A + 10000000000000, B + 10000000000000)
    part2Res += newX * 3 + newY
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
