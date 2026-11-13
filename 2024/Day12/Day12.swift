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

let grid = readLines().map { Array($0.utf8) }
let rows = grid.count
let cols = grid[0].count

// Cells have a border around the grid, so that the neighbours of the edges have their own id
func cell(_ x: Int, _ y: Int) -> Int {
    return (x + 1) * (cols + 2) + y + 1
}

func getPerimeter(_ region: [(Int, Int)], _ points: Set<Int>) -> Int {
    var perimeter = 0
    for (x, y) in region {
        let neighbours = [cell(x - 1, y), cell(x + 1, y), cell(x, y - 1), cell(x, y + 1)]
        perimeter += 4 - neighbours.filter { points.contains($0) }.count
    }
    return perimeter
}

func getSides(_ region: [(Int, Int)], _ points: Set<Int>) -> Int {
    // A polygon has as many sides as corners, so count the corners of every
    // cell. Looking at two perpendicular neighbours (and the cell diagonal to
    // both): if neither is in the region it is an outer corner, and if both
    // are but the diagonal isn't it is an inner corner.
    var corners = 0
    for (x, y) in region {
        for (dx, dy) in [(-1, -1), (-1, 1), (1, -1), (1, 1)] {
            let sideA = points.contains(cell(x + dx, y))
            let sideB = points.contains(cell(x, y + dy))
            let diagonal = points.contains(cell(x + dx, y + dy))
            if (!sideA && !sideB) || (sideA && sideB && !diagonal) { corners += 1 }
        }
    }
    return corners
}

var visited = Array(repeating: Array(repeating: false, count: cols), count: rows)

func dfs(_ x: Int, _ y: Int) -> [(Int, Int)] {
    var stack = [(x, y)]
    var region: [(Int, Int)] = []
    while let (cx, cy) = stack.popLast() {
        if visited[cx][cy] { continue }
        visited[cx][cy] = true
        region.append((cx, cy))
        for (dx, dy) in [(-1, 0), (1, 0), (0, -1), (0, 1)] {
            let nx = cx + dx
            let ny = cy + dy
            if nx >= 0 && nx < rows && ny >= 0 && ny < cols && !visited[nx][ny] && grid[nx][ny] == grid[x][y] {
                stack.append((nx, ny))
            }
        }
    }
    return region
}

var part1Res = 0
var part2Res = 0
for r in 0..<rows {
    for c in 0..<cols where !visited[r][c] {
        let region = dfs(r, c)
        let points = Set(region.map { cell($0.0, $0.1) })
        part1Res += region.count * getPerimeter(region, points)
        part2Res += region.count * getSides(region, points)
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
