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

var area = readLines().map { Array($0.utf8) }
let height = area.count
let width = area[0].count
let (open, trees, yard) = (UInt8(ascii: "."), UInt8(ascii: "|"), UInt8(ascii: "#"))

func nextMinute(_ area: [[UInt8]]) -> [[UInt8]] {
    var newArea = area
    for y in 0..<height {
        for x in 0..<width {
            var numTrees = 0
            var numYards = 0
            for j in max(y - 1, 0)..<min(y + 2, height) {
                for i in max(x - 1, 0)..<min(x + 2, width) where i != x || j != y {
                    if area[j][i] == trees { numTrees += 1 }
                    if area[j][i] == yard { numYards += 1 }
                }
            }
            let acre = area[y][x]
            if acre == open && numTrees >= 3 {
                newArea[y][x] = trees
            } else if acre == trees && numYards >= 3 {
                newArea[y][x] = yard
            } else if acre == yard && !(numYards >= 1 && numTrees >= 1) {
                newArea[y][x] = open
            }
        }
    }
    return newArea
}

func resourceValue(_ area: [[UInt8]]) -> Int {
    let acres = area.flatMap { $0 }
    return acres.filter { $0 == trees }.count * acres.filter { $0 == yard }.count
}

let minutes = 1000000000

// The area ends up repeating, so the far future is somewhere in the loop
var seen: [[[UInt8]]: Int] = [:]
var history: [[[UInt8]]] = []
var minute = 0
while seen[area] == nil {
    seen[area] = minute
    history.append(area)
    area = nextMinute(area)
    minute += 1
}

let loopStart = seen[area]!
let loopLength = minute - loopStart

print("Part 1 res: \(resourceValue(history[10]))")
print("Part 2 res: \(resourceValue(history[loopStart + (minutes - loopStart) % loopLength]))")
