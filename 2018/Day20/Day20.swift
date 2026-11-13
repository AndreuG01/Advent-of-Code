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

struct Pos: Hashable {
    var x: Int
    var y: Int
}

let fileContent = Array(readText())

// Walk the regex once. distances[room] = fewest doors from the start
var pos = Pos(x: 0, y: 0)
var distances = [pos: 0]
var positions: [Pos] = []  // where each open group started
for char in fileContent[1..<(fileContent.count - 1)] {
    if char == "(" {
        positions.append(pos)
    } else if char == ")" {
        pos = positions.removeLast()
    } else if char == "|" {
        pos = positions.last!
    } else {
        let doors = distances[pos]! + 1
        if char == "N" { pos.y -= 1 }
        if char == "S" { pos.y += 1 }
        if char == "E" { pos.x += 1 }
        if char == "W" { pos.x -= 1 }
        distances[pos] = min(distances[pos] ?? doors, doors)
    }
}

let part1Res = distances.values.max()!
let part2Res = distances.values.filter { $0 >= 1000 }.count

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
