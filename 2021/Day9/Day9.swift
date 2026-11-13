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

let allPoints = readLines().map { $0.map { $0.wholeNumberValue! } }
let numRows = allPoints.count
let numColumns = allPoints[0].count
var visited = [[Bool]](repeating: [Bool](repeating: false, count: numColumns), count: numRows)

func neighbors(_ row: Int, _ column: Int) -> [(Int, Int)] {
    return [(row, column - 1), (row, column + 1), (row - 1, column), (row + 1, column)].filter {
        $0.0 >= 0 && $0.0 < numRows && $0.1 >= 0 && $0.1 < numColumns
    }
}

func sizeBassin(_ row: Int, _ column: Int) -> Int {
    if allPoints[row][column] == 9 || visited[row][column] { return 0 }
    visited[row][column] = true
    return 1 + neighbors(row, column).reduce(0) { $0 + sizeBassin($1.0, $1.1) }
}

var part1Res = 0
var bassinSizes: [Int] = []

for row in 0..<numRows {
    for column in 0..<numColumns {
        let currentPoint = allPoints[row][column]
        if neighbors(row, column).allSatisfy({ currentPoint < allPoints[$0.0][$0.1] }) {
            part1Res += currentPoint + 1
            bassinSizes.append(sizeBassin(row, column))
        }
    }
}

let part2Res = bassinSizes.sorted().suffix(3).reduce(1, *)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
