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

// e.g. "#123 @ 3,2: 5x4" -> (123, 3, 2, 5, 4)
let claims = readLines().map { numbersIn($0) }

let side = claims.map { max($0[1] + $0[3], $0[2] + $0[4]) }.max()!
var fabric = [Int](repeating: 0, count: side * side)
for claim in claims {
    for x in claim[1]..<(claim[1] + claim[3]) {
        for y in claim[2]..<(claim[2] + claim[4]) {
            fabric[y * side + x] += 1
        }
    }
}

let part1Res = fabric.filter { $0 >= 2 }.count

var part2Res = 0
for claim in claims {
    var intact = true
    for x in claim[1]..<(claim[1] + claim[3]) {
        for y in claim[2]..<(claim[2] + claim[4]) {
            if fabric[y * side + x] != 1 { intact = false }
        }
    }
    if intact { part2Res = claim[0] }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
