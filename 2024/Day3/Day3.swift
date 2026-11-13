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

let text = Array(readText().utf8)

func startsWith(_ word: String, _ start: Int) -> Bool {
    let bytes = Array(word.utf8)
    if start + bytes.count > text.count { return false }
    for i in 0..<bytes.count where text[start + i] != bytes[i] { return false }
    return true
}

func isDigit(_ i: Int) -> Bool {
    return i < text.count && text[i] >= 48 && text[i] <= 57
}

// Reads a number of 1 to 3 digits at position i, moving i past it
func readNumber(_ i: inout Int) -> Int? {
    var digits = 0
    var value = 0
    while isDigit(i) && digits < 3 {
        value = value * 10 + Int(text[i]) - 48
        digits += 1
        i += 1
    }
    return digits > 0 ? value : nil
}

// The two numbers of a mul(X,Y) instruction starting at position start
func readMul(_ start: Int) -> (Int, Int)? {
    var i = start + 4
    guard let num1 = readNumber(&i), i < text.count, text[i] == UInt8(ascii: ",") else { return nil }
    i += 1
    guard let num2 = readNumber(&i), i < text.count, text[i] == UInt8(ascii: ")") else { return nil }
    return (num1, num2)
}

var part1Res = 0
var part2Res = 0
var doOperation = true

for start in 0..<text.count {
    if startsWith("do()", start) {
        doOperation = true
    } else if startsWith("don't()", start) {
        doOperation = false
    } else if startsWith("mul(", start), let (num1, num2) = readMul(start) {
        part1Res += num1 * num2
        if doOperation { part2Res += num1 * num2 }
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
