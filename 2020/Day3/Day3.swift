import Foundation

func readText() -> String {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines)
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func words(_ line: String, _ separator: Character = " ") -> [String] {
    return line.split(separator: separator).map(String.init)
}

let grid = readLines().map { Array($0) }

func countTrees(_ right: Int, _ down: Int) -> Int {
    var trees = 0
    var col = 0
    for row in stride(from: 0, to: grid.count, by: down) {
        if grid[row][col % grid[row].count] == "#" {  // the pattern repeats to the right
            trees += 1
        }
        col += right
    }
    return trees
}

let part1Res = countTrees(3, 1)
var part2Res = 1

for (right, down) in [(1, 1), (3, 1), (5, 1), (7, 1), (1, 2)] {
    part2Res *= countTrees(right, down)
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
