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

func safeTiles(_ firstRow: String, _ numRows: Int) -> Int {
    let width = firstRow.utf8.count
    // One extra safe tile on each side, so the walls need no special case
    var row = [Bool](repeating: false, count: width + 2)
    var nextRow = row
    for (i, tile) in firstRow.utf8.enumerated() {
        row[i + 1] = tile == UInt8(ascii: "^")
    }

    var safe = 0
    for _ in 0..<numRows {
        for i in 1...width {
            if !row[i] {
                safe += 1
            }
            // All four rules of the puzzle say the same: a tile is a trap when its
            // left and right tiles differ
            nextRow[i] = row[i - 1] != row[i + 1]
        }
        swap(&row, &nextRow)
    }
    return safe
}

let fileContent = readText()

// The example has fewer rows
let rows = inputPath().contains("example") ? 10 : 40

print("Part 1 res: \(safeTiles(fileContent, rows))")
print("Part 2 res: \(safeTiles(fileContent, 400000))")
