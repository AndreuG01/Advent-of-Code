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
    let x: Int
    let y: Int
}

// "#" clay, "|" water passing through, "~" water at rest
var ground: [Pos: Character] = [:]
for line in readLines() {
    let numbers = numbersIn(line)
    for other in numbers[1]...numbers[2] {
        if line.hasPrefix("x") {
            ground[Pos(x: numbers[0], y: other)] = "#"
        } else {
            ground[Pos(x: other, y: numbers[0])] = "#"
        }
    }
}

let minY = ground.keys.map { $0.y }.min()!
let maxY = ground.keys.map { $0.y }.max()!

func at(_ x: Int, _ y: Int) -> Character? {
    return ground[Pos(x: x, y: y)]
}

func solid(_ x: Int, _ y: Int) -> Bool {
    let cell = at(x, y)
    return cell == "#" || cell == "~"
}

// Walk sideways on top of something solid.
// Returns the last x reached and whether a wall stopped the water
func spread(_ start: Int, _ y: Int, _ step: Int) -> (Int, Bool) {
    var x = start
    while true {
        if at(x + step, y) == "#" { return (x, true) }
        x += step
        if !solid(x, y + 1) { return (x, false) }
    }
}

var sources = [Pos(x: 500, y: 0)]
while let source = sources.popLast() {
    let x = source.x
    var y = source.y

    // Fall until landing on something, or leaving the map
    while y < maxY && !solid(x, y + 1) && at(x, y + 1) != "|" {
        y += 1
        ground[Pos(x: x, y: y)] = "|"
    }
    if y >= maxY || at(x, y + 1) == "|" { continue }

    // Fill row by row until the water finds a way out
    while true {
        let (left, leftWall) = spread(x, y, -1)
        let (right, rightWall) = spread(x, y, 1)
        let fill: Character = leftWall && rightWall ? "~" : "|"
        for column in left...right { ground[Pos(x: column, y: y)] = fill }
        if fill == "|" {
            if !leftWall { sources.append(Pos(x: left, y: y)) }
            if !rightWall { sources.append(Pos(x: right, y: y)) }
            break
        }
        y -= 1
    }
}

var part1Res = 0
var part2Res = 0
for (pos, cell) in ground where minY <= pos.y && pos.y <= maxY {
    if cell == "|" || cell == "~" { part1Res += 1 }
    if cell == "~" { part2Res += 1 }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
