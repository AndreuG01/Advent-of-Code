import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

typealias Direction = (row: Int, col: Int)

let fileContent = readLines().map { Array($0.utf8) }
let numRows = fileContent.count
let numCols = fileContent[0].count

let slash = UInt8(ascii: "/"), backslash = UInt8(ascii: "\\"), pipe = UInt8(ascii: "|"), dash = UInt8(ascii: "-")

func nextDirections(_ tile: UInt8, _ direction: Direction) -> [Direction] {
    let (rowDir, colDir) = direction
    if tile == slash { return [(-colDir, -rowDir)] }
    if tile == backslash { return [(colDir, rowDir)] }
    if tile == pipe && colDir != 0 { return [(-1, 0), (1, 0)] }
    if tile == dash && rowDir != 0 { return [(0, -1), (0, 1)] }
    return [direction]
}

// Bit of a direction in the seen grid
func directionBit(_ direction: Direction) -> UInt8 {
    if direction.row == -1 { return 1 }
    if direction.row == 1 { return 2 }
    return direction.col == -1 ? 4 : 8
}

func energized(_ startRow: Int, _ startCol: Int, _ startDirection: Direction) -> Int {
    var seen = [UInt8](repeating: 0, count: numRows * numCols)
    var beams: [(row: Int, col: Int, direction: Direction)] = [(startRow, startCol, startDirection)]
    while let (row, col, direction) = beams.popLast() {
        if row < 0 || row >= numRows || col < 0 || col >= numCols { continue }
        let bit = directionBit(direction)
        if seen[row * numCols + col] & bit != 0 { continue }
        seen[row * numCols + col] |= bit
        for newDirection in nextDirections(fileContent[row][col], direction) {
            beams.append((row + newDirection.row, col + newDirection.col, newDirection))
        }
    }
    return seen.filter { $0 != 0 }.count
}

let part1Res = energized(0, 0, (0, 1))

// Part 2: the beam can enter from any edge tile, heading away from that edge
var part2Res = 0
for row in 0..<numRows {
    part2Res = max(part2Res, energized(row, 0, (0, 1)), energized(row, numCols - 1, (0, -1)))
}
for col in 0..<numCols {
    part2Res = max(part2Res, energized(0, col, (1, 0)), energized(numRows - 1, col, (-1, 0)))
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
