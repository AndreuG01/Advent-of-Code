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

let fileContent = readText()
let numRecipes = Int(fileContent)!
let target = fileContent.utf8.map { Int($0) - 48 }

var scores = [3, 7]
var elf1 = 0
var elf2 = 1
var matched = 0  // scores checked so far against the target
var part2Res = 0

while part2Res == 0 || scores.count < numRecipes + 10 {
    let total = scores[elf1] + scores[elf2]
    if total >= 10 { scores.append(total / 10) }
    scores.append(total % 10)
    elf1 = (elf1 + 1 + scores[elf1]) % scores.count
    elf2 = (elf2 + 1 + scores[elf2]) % scores.count

    // A round can add two scores, so look at every new position
    while part2Res == 0 && matched + target.count <= scores.count {
        var same = true
        for i in 0..<target.count where scores[matched + i] != target[i] { same = false }
        if same { part2Res = matched }
        matched += 1
    }
}

let part1Res = scores[numRecipes..<(numRecipes + 10)].map(String.init).joined()

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
