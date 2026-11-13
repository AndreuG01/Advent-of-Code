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

let lines = readLines()

// The program only stops when a generated number equals register 0, so the
// program is this same loop written directly, reading its two constants from
// the input (the first line is the #ip one)
let seed = numbersIn(lines[8])[0]
let multiplier = numbersIn(lines[12])[1]

func nextValue(_ start: Int) -> Int {
    var bits = start | 65536
    var value = seed
    while true {
        value = (((value + (bits & 255)) & 16777215) * multiplier) & 16777215
        if bits < 256 { return value }
        bits /= 256
    }
}

// Part 1: the first number generated stops the program soonest.
// Part 2: the numbers end up repeating, so the last new one takes the longest
var seen: Set<Int> = []
var value = nextValue(0)
let part1Res = value
var part2Res = 0
while !seen.contains(value) {
    seen.insert(value)
    part2Res = value
    value = nextValue(value)
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
