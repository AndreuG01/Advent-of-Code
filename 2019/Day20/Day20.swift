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

struct Point: Hashable {
    let x: Int
    let y: Int
}

struct State: Hashable {
    let cell: Point
    let level: Int
}

// Not trimmed at the start: the first lines start with spaces that matter
var raw = try! String(contentsOfFile: inputPath(), encoding: .utf8)
while raw.hasSuffix("\n") {
    raw.removeLast()
}
var grid = raw.split(separator: "\n", omittingEmptySubsequences: false).map { Array($0.utf8) }
let height = grid.count
let width = grid.map { $0.count }.max()!
let space = UInt8(ascii: " ")
let dot = UInt8(ascii: ".")
for y in 0..<height {
    grid[y] += [UInt8](repeating: space, count: width - grid[y].count)
}

func isUpper(_ x: Int, _ y: Int) -> Bool {
    return x < width && y < height && UInt8(ascii: "A") <= grid[y][x] && grid[y][x] <= UInt8(ascii: "Z")
}

func letters(_ a: UInt8, _ b: UInt8) -> String {
    return String(decoding: [a, b], as: UTF8.self)
}

// labels[name] = the open cells next to that label
var labels: [String: [Point]] = [:]
for y in 0..<height {
    for x in 0..<width where isUpper(x, y) {
        // Each label is read once, from its first letter
        if isUpper(x + 1, y) {
            let next = x + 2 < width && grid[y][x + 2] == dot
            labels[letters(grid[y][x], grid[y][x + 1]), default: []].append(Point(x: next ? x + 2 : x - 1, y: y))
        } else if isUpper(x, y + 1) {
            let next = y + 2 < height && grid[y + 2][x] == dot
            labels[letters(grid[y][x], grid[y + 1][x]), default: []].append(Point(x: x, y: next ? y + 2 : y - 1))
        }
    }
}

func isOuter(_ cell: Point) -> Bool {
    return cell.x == 2 || cell.y == 2 || cell.x == width - 3 || cell.y == height - 3
}

// portals[cell] = (where it leads, how the level changes)
var portals: [Point: (target: Point, change: Int)] = [:]
for cells in labels.values where cells.count == 2 {
    portals[cells[0]] = (cells[1], isOuter(cells[0]) ? -1 : 1)
    portals[cells[1]] = (cells[0], isOuter(cells[1]) ? -1 : 1)
}

let start = labels["AA"]![0]
let end = labels["ZZ"]![0]

func shortestPath(_ recursive: Bool) -> Int {
    let first = State(cell: start, level: 0)
    var queue = [(first, 0)]
    var seen: Set<State> = [first]
    var next = 0
    while next < queue.count {
        let (state, steps) = queue[next]
        next += 1
        if state.cell == end && state.level == 0 { return steps }
        var moves: [State] = []
        for (dx, dy) in [(1, 0), (-1, 0), (0, 1), (0, -1)] {
            let nx = state.cell.x + dx, ny = state.cell.y + dy
            if grid[ny][nx] == dot {
                moves.append(State(cell: Point(x: nx, y: ny), level: state.level))
            }
        }
        if let portal = portals[state.cell] {
            if !recursive {
                moves.append(State(cell: portal.target, level: 0))
            } else if 0 <= state.level + portal.change && state.level + portal.change <= portals.count {
                moves.append(State(cell: portal.target, level: state.level + portal.change))
            }
        }
        for move in moves where !seen.contains(move) {
            seen.insert(move)
            queue.append((move, steps + 1))
        }
    }
    return 0
}

print("Part 1 res: \(shortestPath(false))")
print("Part 2 res: \(shortestPath(true))")
