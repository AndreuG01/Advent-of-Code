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

// Every integer in the text, with its sign
func findNumbers(_ text: String) -> [Int] {
    let chars = Array(text.utf8)
    let minus = UInt8(ascii: "-")
    let isDigit: (UInt8) -> Bool = { $0 >= 48 && $0 <= 57 }
    var numbers: [Int] = []
    var i = 0
    while i < chars.count {
        let negative = chars[i] == minus && i + 1 < chars.count && isDigit(chars[i + 1])
        if negative || isDigit(chars[i]) {
            let start = i
            i += 1
            while i < chars.count && isDigit(chars[i]) { i += 1 }
            numbers.append(Int(String(decoding: chars[start..<i], as: UTF8.self))!)
        } else {
            i += 1
        }
    }
    return numbers
}

struct Point: Hashable {
    let x: Int
    let y: Int
}

func countOverlaps(_ fileContent: [String], diagonals: Bool) -> Int {
    var allPointsCounter: [Point: Int] = [:]
    for line in fileContent {
        let numbers = findNumbers(line)
        let x1 = numbers[0], y1 = numbers[1], x2 = numbers[2], y2 = numbers[3]

        if x1 != x2 && y1 != y2 && !diagonals { continue }

        // Each step moves x and y by -1, 0 or 1
        let stepX = (x2 - x1).signum()
        let stepY = (y2 - y1).signum()
        for i in 0...max(abs(x2 - x1), abs(y2 - y1)) {
            allPointsCounter[Point(x: x1 + i * stepX, y: y1 + i * stepY), default: 0] += 1
        }
    }
    return allPointsCounter.values.filter { $0 > 1 }.count
}

let fileContent = readLines()

let part1Res = countOverlaps(fileContent, diagonals: false)
let part2Res = countOverlaps(fileContent, diagonals: true)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
