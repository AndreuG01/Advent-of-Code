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

let serial = Int(readText())!
let size = 300

func powerLevel(_ x: Int, _ y: Int) -> Int {
    let rackId = x + 10
    let power = (rackId * y + serial) * rackId
    return (power / 100) % 10 - 5
}

// sums[y][x] = total power of the rectangle from (1, 1) to (x, y), so that the
// total of any square takes four lookups
var sums = [[Int]](repeating: [Int](repeating: 0, count: size + 1), count: size + 1)
for y in 1...size {
    for x in 1...size {
        sums[y][x] = powerLevel(x, y) + sums[y - 1][x] + sums[y][x - 1] - sums[y - 1][x - 1]
    }
}

func bestSquare(_ square: Int) -> (Int, Int, Int) {
    var best = (-1000000000, 0, 0)
    for y in 1...(size - square + 1) {
        for x in 1...(size - square + 1) {
            let total = sums[y + square - 1][x + square - 1] - sums[y - 1][x + square - 1] - sums[y + square - 1][x - 1] + sums[y - 1][x - 1]
            if total > best.0 { best = (total, x, y) }
        }
    }
    return best
}

let (_, firstX, firstY) = bestSquare(3)
let part1Res = "\(firstX),\(firstY)"

var part2Res = ""
var bestTotal = -1000000000
for square in 1...size {
    let (total, x, y) = bestSquare(square)
    if total > bestTotal {
        bestTotal = total
        part2Res = "\(x),\(y),\(square)"
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
