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

var leftNums: [Int] = []
var rightNums: [Int] = []
for line in fileContent {
    let parsedLine = words(line)
    leftNums.append(Int(parsedLine[0])!)
    rightNums.append(Int(parsedLine[1])!)
}
leftNums.sort()
rightNums.sort()

var rightCounter: [Int: Int] = [:]
for num in rightNums {
    rightCounter[num, default: 0] += 1
}

var part1Res = 0
var part2Res = 0
for i in 0..<leftNums.count {
    part1Res += abs(rightNums[i] - leftNums[i])
    part2Res += leftNums[i] * rightCounter[leftNums[i], default: 0]
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
