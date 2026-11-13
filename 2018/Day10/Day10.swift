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

// Each letter is 6 wide and 10 tall, one row after the other
let font: [String: String] = [
    "..##.. .#..#. #....# #....# #....# ###### #....# #....# #....# #....#": "A",
    "#####. #....# #....# #....# #####. #....# #....# #....# #....# #####.": "B",
    ".####. #....# #..... #..... #..... #..... #..... #..... #....# .####.": "C",
    "###### #..... #..... #..... #####. #..... #..... #..... #..... ######": "E",
    "###### #..... #..... #..... #####. #..... #..... #..... #..... #.....": "F",
    ".####. #....# #..... #..... #..... #..### #....# #....# #...## .###.#": "G",
    "#....# #....# #....# #....# ###### #....# #....# #....# #....# #....#": "H",
    "...### ....#. ....#. ....#. ....#. ....#. ....#. #...#. #...#. .###..": "J",
    "#....# #...#. #..#.. #.#... ##.... ##.... #.#... #..#.. #...#. #....#": "K",
    "#..... #..... #..... #..... #..... #..... #..... #..... #..... ######": "L",
    "#....# ##...# ##...# #.#..# #.#..# #..#.# #..#.# #...## #...## #....#": "N",
    "#####. #....# #....# #....# #####. #..... #..... #..... #..... #.....": "P",
    "#####. #....# #....# #....# #####. #..#.. #...#. #...#. #....# #....#": "R",
    "#....# #....# .#..#. .#..#. ..##.. ..##.. .#..#. .#..#. #....# #....#": "X",
    "###### .....# .....# ....#. ...#.. ..#... .#.... #..... #..... ######": "Z",
]

// e.g. "position=< 9,  1> velocity=< 0,  2>"
let points = readLines().map { numbersIn($0) }

func heightAt(_ second: Int) -> Int {
    let ys = points.map { $0[1] + $0[3] * second }
    return ys.max()! - ys.min()!
}

// The points come together and then spread again: the message is at the smallest height
var second = 0
while heightAt(second + 1) < heightAt(second) {
    second += 1
}

let xs = points.map { $0[0] + $0[2] * second }
let ys = points.map { $0[1] + $0[3] * second }
var stars: Set<[Int]> = []
for i in 0..<points.count { stars.insert([xs[i], ys[i]]) }

// Letters are 6 wide with 2 columns between them
var message = ""
for left in stride(from: xs.min()!, through: xs.max()!, by: 8) {
    var rows: [String] = []
    for y in ys.min()!...ys.max()! {
        rows.append(String((left..<(left + 6)).map { stars.contains([$0, y]) ? "#" : "." as Character }))
    }
    message += font[rows.joined(separator: " ")] ?? "?"
}

print("Part 1 res: \(message)")
print("Part 2 res: \(second)")
