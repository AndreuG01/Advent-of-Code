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

func commonLetters(_ a: [Character], _ b: [Character]) -> String {
    return String(zip(a, b).filter { $0 == $1 }.map { $0.0 })
}

let boxIds = readLines().map { Array($0) }

var twos = 0
var threes = 0
for boxId in boxIds {
    var counts: [Character: Int] = [:]
    for letter in boxId { counts[letter, default: 0] += 1 }
    if counts.values.contains(2) { twos += 1 }
    if counts.values.contains(3) { threes += 1 }
}
let part1Res = twos * threes

// Two ids that differ in exactly one position
var part2Res = ""
for i in 0..<boxIds.count {
    for j in (i + 1)..<boxIds.count {
        let common = commonLetters(boxIds[i], boxIds[j])
        if common.count == boxIds[i].count - 1 && part2Res.isEmpty {
            part2Res = common
        }
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
