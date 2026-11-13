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

struct Split: Hashable {
    let stone: Int
    let numTimes: Int
}

var allSplits: [Split: Int] = [:]  // (x, y) = num_stones --> num_stones generated if stone with id x is splitted y times

func recursiveSolve(_ stone: Int, _ numTimes: Int) -> Int {
    let key = Split(stone: stone, numTimes: numTimes)
    if let res = allSplits[key] { return res }

    let digits = Array(String(stone))
    var res: Int
    if numTimes == 0 {
        res = 1
    } else if stone == 0 {
        res = recursiveSolve(1, numTimes - 1)
    } else if digits.count % 2 == 0 {
        let half = digits.count / 2
        res = recursiveSolve(Int(String(digits[..<half]))!, numTimes - 1) + recursiveSolve(Int(String(digits[half...]))!, numTimes - 1)
    } else {
        res = recursiveSolve(stone * 2024, numTimes - 1)
    }

    allSplits[key] = res
    return res
}

let fileContent = readText()

var part1Res = 0
var part2Res = 0
for stone in words(fileContent) {
    part1Res += recursiveSolve(Int(stone)!, 25)
    part2Res += recursiveSolve(Int(stone)!, 75)
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
