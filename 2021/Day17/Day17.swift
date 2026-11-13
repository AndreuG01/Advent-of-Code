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

// Every integer in the text, with its sign
func findNumbers(_ text: String) -> [Int] {
    let chars = Array(text.utf8)
    let minus = UInt8(ascii: "-")
    let isDigit: (UInt8) -> Bool = { $0 >= 48 && $0 <= 57 }
    var numbers: [Int] = []
    var i = 0
    while i < chars.count {
        let negative = chars[i] == minus && i + 1 < chars.count && isDigit(chars[i + 1])
        if negative || isDigit(chars[i]) {
            let start = i
            i += 1
            while i < chars.count && isDigit(chars[i]) { i += 1 }
            numbers.append(Int(String(decoding: chars[start..<i], as: UTF8.self))!)
        } else {
            i += 1
        }
    }
    return numbers
}

// "target area: x=20..30, y=-10..-5"
let target = findNumbers(readText())

// Returns the highest y reached, or -1 if the probe never stops inside the target
func launch(_ startX: Int, _ startY: Int) -> Int {
    var velocityX = startX
    var velocityY = startY
    var x = 0
    var y = 0
    var highest = 0
    while x <= target[1] && y >= target[2] {
        x += velocityX
        y += velocityY
        highest = max(highest, y)
        if x >= target[0] && x <= target[1] && y >= target[2] && y <= target[3] { return highest }
        velocityX = max(velocityX - 1, 0)
        velocityY -= 1
    }
    return -1
}

var part1Res = 0
var part2Res = 0

for velocityX in 1...target[1] {
    // Going up, the probe comes back to y = 0 with the same speed, so a bigger velocityY overshoots
    for velocityY in target[2]...(-target[2]) {
        let highest = launch(velocityX, velocityY)
        if highest != -1 {
            part1Res = max(part1Res, highest)
            part2Res += 1
        }
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
