import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func solve(_ positions: [(Int, Int)], _ increase: Int, _ doubleRows: [Int], _ doubleCols: [Int]) -> Int {
    var res = 0
    for i in 0..<positions.count {
        for j in (i + 1)..<max(i + 1, positions.count) {
            let (rowA, colA) = positions[i]
            let (rowB, colB) = positions[j]

            let rows = doubleRows.filter { min(rowA, rowB) <= $0 && $0 <= max(rowA, rowB) }.count
            let cols = doubleCols.filter { min(colA, colB) <= $0 && $0 <= max(colA, colB) }.count

            // Manhattan distance between the pair of galaxies
            res += abs(rowA - rowB) + abs(colA - colB) + (rows + cols) * increase
        }
    }
    return res
}

let fileContent = readLines().map { Array($0) }

// First, expand the input
var doubleRows: [Int] = []
var doubleCols: [Int] = []

for (i, line) in fileContent.enumerated() where !line.contains("#") {
    doubleRows.append(i)
}

for j in 0..<fileContent[0].count where fileContent.allSatisfy({ $0[j] != "#" }) {
    doubleCols.append(j)
}

// Store positions where galaxies are included
var positions: [(Int, Int)] = []
for (i, line) in fileContent.enumerated() {
    for (j, char) in line.enumerated() where char == "#" {
        positions.append((i, j))
    }
}

print("Part 1 res: \(solve(positions, 1, doubleRows, doubleCols))")
print("Part 2 res: \(solve(positions, 999999, doubleRows, doubleCols))")
