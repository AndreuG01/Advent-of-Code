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

let EMPTY = UInt8(ascii: ".")

// Moves everybody of one herd at once. Returns if anybody moved.
func moveHerd(_ seaFloor: inout [[UInt8]], _ herd: UInt8, _ rowStep: Int, _ columnStep: Int) -> Bool {
    let numRows = seaFloor.count
    let numColumns = seaFloor[0].count
    var moves: [(Int, Int, Int, Int)] = []
    for i in 0..<numRows {
        for j in 0..<numColumns where seaFloor[i][j] == herd {
            let nextRow = (i + rowStep) % numRows
            let nextColumn = (j + columnStep) % numColumns
            if seaFloor[nextRow][nextColumn] == EMPTY {
                moves.append((i, j, nextRow, nextColumn))
            }
        }
    }
    for (i, j, nextRow, nextColumn) in moves {
        seaFloor[i][j] = EMPTY
        seaFloor[nextRow][nextColumn] = herd
    }
    return !moves.isEmpty
}

var seaFloor = readLines().map { Array($0.utf8) }

var part1Res = 1
let part2Res = 0  // Day 25 has no puzzle for part 2

while true {
    let movedEast = moveHerd(&seaFloor, UInt8(ascii: ">"), 0, 1)
    let movedSouth = moveHerd(&seaFloor, UInt8(ascii: "v"), 1, 0)
    if !movedEast && !movedSouth { break }
    part1Res += 1
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
