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

// Not readText() here: the spaces at the start of the first line matter
let diagram = try! String(contentsOfFile: inputPath(), encoding: .utf8)
    .split(separator: "\n")
    .map { Array($0) }

func tile(_ row: Int, _ col: Int) -> Character {
    if row >= 0 && row < diagram.count && col >= 0 && col < diagram[row].count {
        return diagram[row][col]
    }
    return " "
}

var part1Res = ""
var part2Res = 0

var row = 0
var col = diagram[0].firstIndex(of: "|")!
var dRow = 1
var dCol = 0
while tile(row, col) != " " {
    let current = tile(row, col)
    if current.isLetter {
        part1Res.append(current)
    } else if current == "+" {
        // Turn left or right, whichever side has a line
        if tile(row + dCol, col + dRow) != " " {
            (dRow, dCol) = (dCol, dRow)
        } else {
            (dRow, dCol) = (-dCol, -dRow)
        }
    }
    row += dRow
    col += dCol
    part2Res += 1
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
