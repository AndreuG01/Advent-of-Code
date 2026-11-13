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

typealias Pattern = [[Character]]

func rotate(_ pattern: Pattern) -> Pattern {
    let size = pattern.count
    return (0..<size).map { row in (0..<size).map { col in pattern[size - 1 - col][row] } }
}

func parse(_ text: String) -> Pattern {
    return words(text, "/").map { Array($0) }
}

func enhance(_ grid: Pattern, _ rules: [Pattern: Pattern]) -> Pattern {
    let block = grid.count % 2 == 0 ? 2 : 3
    var newGrid: Pattern = []
    for top in stride(from: 0, to: grid.count, by: block) {
        var newRows = Pattern(repeating: [], count: block + 1)
        for left in stride(from: 0, to: grid.count, by: block) {
            let square = (0..<block).map { Array(grid[top + $0][left..<(left + block)]) }
            for (i, row) in rules[square]!.enumerated() {
                newRows[i] += row
            }
        }
        newGrid += newRows
    }
    return newGrid
}

func pixelsOn(_ grid: Pattern) -> Int {
    return grid.reduce(0) { $0 + $1.filter { $0 == "#" }.count }
}

// Store every rotation and flip of each rule, so a lookup is enough
var rules: [Pattern: Pattern] = [:]
for line in readLines() {
    let parts = line.components(separatedBy: " => ")
    var pattern = parse(parts[0])
    let result = parse(parts[1])
    for _ in 0..<4 {
        pattern = rotate(pattern)
        rules[pattern] = result
        rules[pattern.reversed()] = result
    }
}

// The example only has rules for two enhancements
let example = inputPath().contains("example")
let part1Iterations = example ? 2 : 5
let part2Iterations = example ? 2 : 18

var part1Res = 0
var grid = parse(".#./..#/###")
for iteration in 1...part2Iterations {
    grid = enhance(grid, rules)
    if iteration == part1Iterations {
        part1Res = pixelsOn(grid)
    }
}
let part2Res = pixelsOn(grid)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
