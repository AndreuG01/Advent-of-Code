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

let SIZE_MATRIX = 10

var values = readLines().map { $0.map { $0.wholeNumberValue! } }
var flashed = [[Bool]](repeating: [Bool](repeating: false, count: SIZE_MATRIX), count: SIZE_MATRIX)

func flash(_ row: Int, _ column: Int, _ start: Int) -> Int {
    var flashes = start
    if row >= 0 && row < SIZE_MATRIX && column >= 0 && column < SIZE_MATRIX {
        values[row][column] += 1
        if flashed[row][column] {
            values[row][column] = 0
            return flashes
        }
        if values[row][column] > 9 {
            flashed[row][column] = true
            flashes += 1
            for i in [row + 1, row - 1, row] {
                for j in [column, column + 1, column - 1] where i != row || j != column {
                    flashes = flash(i, j, flashes)
                }
            }
            values[row][column] = 0
        }
    }
    return flashes
}

func step() -> Int {
    flashed = [[Bool]](repeating: [Bool](repeating: false, count: SIZE_MATRIX), count: SIZE_MATRIX)
    var flashes = 0
    // First, we increase the energy value by 1
    for row in 0..<SIZE_MATRIX {
        for column in 0..<SIZE_MATRIX {
            values[row][column] += 1
        }
    }
    // We look for flashed octopus
    for row in 0..<SIZE_MATRIX {
        for column in 0..<SIZE_MATRIX where values[row][column] > 9 {
            flashes += flash(row, column, 0)
        }
    }
    return flashes
}

var part1Res = 0
var part2Res = 0

// All the octopuses are at 0 when they flash at the same time
while values.joined().contains(where: { $0 != 0 }) {
    let flashes = step()
    part2Res += 1
    if part2Res <= 100 { part1Res += flashes }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
