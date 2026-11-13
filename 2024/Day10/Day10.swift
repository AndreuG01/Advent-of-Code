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

let grid = readLines().map { $0.utf8.map { Int($0) - 48 } }

// Returns how many paths reach a 9 from (x, y), noting which 9s they end in
func findAllPaths(_ x: Int, _ y: Int, _ destinations: inout Set<Int>) -> Int {
    if grid[x][y] == 9 {
        destinations.insert(x * grid[0].count + y)
        return 1
    }
    var paths = 0
    for (dx, dy) in [(-1, 0), (1, 0), (0, -1), (0, 1)] {
        let nx = x + dx
        let ny = y + dy
        if nx >= 0 && nx < grid.count && ny >= 0 && ny < grid[0].count && grid[nx][ny] - grid[x][y] == 1 {
            paths += findAllPaths(nx, ny, &destinations)
        }
    }
    return paths
}

var part1Res = 0
var part2Res = 0
for i in 0..<grid.count {
    for j in 0..<grid[0].count where grid[i][j] == 0 {
        var destinations = Set<Int>()
        part2Res += findAllPaths(i, j, &destinations)
        part1Res += destinations.count
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
