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

// Number of tiles of the shortest path, or 0 if there is no path
func bfsPath(_ blockedPositions: ArraySlice<(Int, Int)>, _ dims: Int) -> Int {
    // Tiles on the way here, -1 if blocked
    var tiles = Array(repeating: Array(repeating: 0, count: dims), count: dims)
    for (x, y) in blockedPositions { tiles[x][y] = -1 }

    var queue = [(0, 0)]
    var head = 0
    tiles[0][0] = 1
    while head < queue.count {
        let (x, y) = queue[head]
        head += 1
        if x == dims - 1 && y == dims - 1 { return tiles[x][y] }
        for (dx, dy) in [(-1, 0), (1, 0), (0, -1), (0, 1)] {
            let nx = x + dx
            let ny = y + dy
            if nx >= 0 && nx < dims && ny >= 0 && ny < dims && tiles[nx][ny] == 0 {
                tiles[nx][ny] = tiles[x][y] + 1
                queue.append((nx, ny))
            }
        }
    }
    return 0
}

let fileContent = readLines()

let numBytes = 1024
var blockedPositions: [(Int, Int)] = []
for line in fileContent {
    let parts = words(line, ",").map { Int($0)! }
    blockedPositions.append((parts[1], parts[0]))
}

let dims = 71
let part1Res = bfsPath(blockedPositions.prefix(numBytes + 1), dims) - 1

// Binary search for part 2, to do a "speeded up brute force approach"
var left = 0
var right = blockedPositions.count - 1
var firstFailure = -1
while left <= right {
    let idx = left + (right - left) / 2
    if bfsPath(blockedPositions.prefix(idx), dims) > 0 {
        left = idx + 1
    } else {
        firstFailure = idx
        right = idx - 1
    }
}

// Reverse it because we have reversed it when reading the input. Without
// any failure the index counts from the end, as a negative index does in Python.
var last = firstFailure - 1
if last < 0 { last += blockedPositions.count }
let firstPos = blockedPositions[last]

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(firstPos.1),\(firstPos.0)")
