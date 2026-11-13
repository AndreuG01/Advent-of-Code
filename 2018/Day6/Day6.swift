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

let coordinates = readLines().map { numbersIn($0) }

// The example uses a smaller limit than the real input
let maxTotal = inputPath().contains("example") ? 32 : 10000

let minX = coordinates.map { $0[0] }.min()!
let maxX = coordinates.map { $0[0] }.max()!
let minY = coordinates.map { $0[1] }.min()!
let maxY = coordinates.map { $0[1] }.max()!

var part2Res = 0
var areas = [Int](repeating: 0, count: coordinates.count)
var infinite: Set<Int> = []
for x in minX...maxX {
    for y in minY...maxY {
        let distances = coordinates.map { abs(x - $0[0]) + abs(y - $0[1]) }
        let closest = distances.min()!

        if distances.reduce(0, +) < maxTotal { part2Res += 1 }

        if distances.filter({ $0 == closest }).count == 1 {
            let owner = distances.firstIndex(of: closest)!
            areas[owner] += 1
            // An area that reaches the border keeps growing outside of it
            if x == minX || x == maxX || y == minY || y == maxY { infinite.insert(owner) }
        }
    }
}

let part1Res = (0..<areas.count).filter { !infinite.contains($0) }.map { areas[$0] }.max()!

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
