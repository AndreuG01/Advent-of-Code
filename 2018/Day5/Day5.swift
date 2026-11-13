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

func react(_ polymer: [UInt8]) -> Int {
    // Same letter, opposite case: their codes differ by exactly 32
    var stack: [UInt8] = []
    for unit in polymer {
        if let last = stack.last, abs(Int(last) - Int(unit)) == 32 {
            stack.removeLast()
        } else {
            stack.append(unit)
        }
    }
    return stack.count
}

let polymer = Array(readText().utf8)

let part1Res = react(polymer)

var part2Res = polymer.count
for letter in UInt8(97)...UInt8(122) {
    // Upper case letters are 32 below the lower case ones
    let without = polymer.filter { $0 != letter && $0 != letter - 32 }
    part2Res = min(part2Res, react(without))
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
