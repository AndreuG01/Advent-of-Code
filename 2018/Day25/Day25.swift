import Foundation

func inputPath() -> String {
    return CommandLine.arguments[1]
}

func readText() -> String {
    let text = try! String(contentsOfFile: inputPath(), encoding: .utf8)
    var end = text.endIndex
    while end > text.startIndex && text[text.index(before: end)].isWhitespace {
        end = text.index(before: end)
    }
    return String(text[..<end])
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

// Every integer in a line, with its sign when it has one
func numbersIn(_ line: String) -> [Int] {
    let chars = Array(line.utf8)
    var numbers: [Int] = []
    var i = 0
    func isDigit(_ c: UInt8) -> Bool { return c >= 48 && c <= 57 }
    while i < chars.count {
        let negative = chars[i] == 45 && i + 1 < chars.count && isDigit(chars[i + 1])
        if isDigit(chars[i]) || negative {
            var end = i + (negative ? 1 : 0)
            var value = 0
            while end < chars.count && isDigit(chars[end]) {
                value = value * 10 + Int(chars[end]) - 48
                end += 1
            }
            numbers.append(negative ? -value : value)
            i = end
        } else {
            i += 1
        }
    }
    return numbers
}

let points = readLines().map { numbersIn($0) }

func distance(_ a: [Int], _ b: [Int]) -> Int {
    return zip(a, b).map { abs($0 - $1) }.reduce(0, +)
}

// Flood fill: every point reached from a new one is in its constellation
var part1Res = 0
var visited = [Bool](repeating: false, count: points.count)
for start in 0..<points.count where !visited[start] {
    part1Res += 1
    visited[start] = true
    var pending = [start]
    while let curr = pending.popLast() {
        for other in 0..<points.count where !visited[other] && distance(points[curr], points[other]) <= 3 {
            visited[other] = true
            pending.append(other)
        }
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: 0")
