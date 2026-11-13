import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

struct Pos: Hashable {
    var row: Int
    var col: Int
}

let fileContent = readLines().map { Array($0) }
let numRows = fileContent.count
let numCols = fileContent[0].count

let start = Pos(row: 0, col: fileContent[0].firstIndex(of: ".")!)
let end = Pos(row: numRows - 1, col: fileContent[numRows - 1].firstIndex(of: ".")!)

let slopes: [Character: (Int, Int)] = ["^": (-1, 0), "v": (1, 0), "<": (0, -1), ">": (0, 1)]
let allDirections = [(-1, 0), (1, 0), (0, -1), (0, 1)]

func neighbours(_ pos: Pos, _ useSlopes: Bool) -> [Pos] {
    var directions = allDirections
    if useSlopes, let slope = slopes[fileContent[pos.row][pos.col]] { directions = [slope] }

    var res: [Pos] = []
    for (rowDir, colDir) in directions {
        let newRow = pos.row + rowDir
        let newCol = pos.col + colDir
        if 0 <= newRow && newRow < numRows && 0 <= newCol && newCol < numCols && fileContent[newRow][newCol] != "#" {
            res.append(Pos(row: newRow, col: newCol))
        }
    }
    return res
}

// The map is made of long corridors: keep only the junctions and the length of the
// corridors between them. The start is junction 0 and the end is junction 1
func buildGraph(_ useSlopes: Bool) -> [[(next: Int, length: Int)]] {
    var junctions = [start, end]
    for row in 0..<numRows {
        for col in 0..<numCols {
            let pos = Pos(row: row, col: col)
            if fileContent[row][col] != "#" && neighbours(pos, false).count > 2 { junctions.append(pos) }
        }
    }

    var ids: [Pos: Int] = [:]
    for (i, junction) in junctions.enumerated() { ids[junction] = i }

    var graph = [[(next: Int, length: Int)]](repeating: [], count: junctions.count)
    for (i, junction) in junctions.enumerated() {
        for first in neighbours(junction, useSlopes) {
            var previous = junction
            var pos = first
            var length = 1
            var blocked = false
            while ids[pos] == nil {
                let options = neighbours(pos, useSlopes).filter { $0 != previous }
                if options.isEmpty {
                    blocked = true  // A slope going against us
                    break
                }
                previous = pos
                pos = options[0]
                length += 1
            }
            if !blocked { graph[i].append((ids[pos]!, length)) }
        }
    }
    return graph
}

func longestHike(_ graph: [[(next: Int, length: Int)]]) -> Int {
    var visited = [Bool](repeating: false, count: graph.count)

    // -1 when the end cannot be reached from here
    func search(_ pos: Int) -> Int {
        if pos == 1 { return 0 }
        var best = -1
        visited[pos] = true
        for (next, length) in graph[pos] where !visited[next] {
            let res = search(next)
            if res != -1 && res + length > best { best = res + length }
        }
        visited[pos] = false
        return best
    }

    return search(0)
}

print("Part 1 res: \(longestHike(buildGraph(true)))")
print("Part 2 res: \(longestHike(buildGraph(false)))")
