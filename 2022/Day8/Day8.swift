import Foundation

func inputPath() -> String {
    return CommandLine.arguments[1]
}

func readRaw() -> String {
    return try! String(contentsOfFile: inputPath(), encoding: .utf8)
}

func readText() -> String {
    return readRaw().trimmingCharacters(in: .whitespacesAndNewlines)
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func words(_ line: String, _ separator: Character = " ") -> [String] {
    return line.split(separator: separator).map(String.init)
}

// Returns how many trees are seen and if the view reaches the edge
func look(_ currTree: UInt8, _ lineOfTrees: [UInt8]) -> (score: Int, edge: Bool) {
    var score = 0
    for tree in lineOfTrees {
        score += 1
        if tree >= currTree { return (score, false) }
    }
    return (score, true)
}

let trees = readLines().map { Array($0.utf8) }
let rows = trees.count
let columns = trees[0].count

var part1Res = 0
var part2Res = 0

for i in 0..<rows {
    for j in 0..<columns {
        let currTree = trees[i][j]
        let left = look(currTree, Array(trees[i][0..<j].reversed()))
        let right = look(currTree, Array(trees[i][(j + 1)...]))
        let top = look(currTree, (0..<i).reversed().map { trees[$0][j] })
        let bottom = look(currTree, ((i + 1)..<rows).map { trees[$0][j] })

        part2Res = max(part2Res, left.score * right.score * top.score * bottom.score)
        if left.edge || right.edge || top.edge || bottom.edge { part1Res += 1 }
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
