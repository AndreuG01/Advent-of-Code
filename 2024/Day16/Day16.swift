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

// A min-heap of (score, state)
struct Heap {
    var items: [(Int, Int)] = []
    var isEmpty: Bool { return items.isEmpty }

    mutating func push(_ item: (Int, Int)) {
        items.append(item)
        var child = items.count - 1
        while child > 0 {
            let parent = (child - 1) / 2
            if items[parent].0 <= items[child].0 { break }
            items.swapAt(parent, child)
            child = parent
        }
    }

    mutating func pop() -> (Int, Int) {
        let top = items[0]
        let last = items.removeLast()
        if !items.isEmpty {
            items[0] = last
            var parent = 0
            while true {
                var smallest = parent
                for child in [2 * parent + 1, 2 * parent + 2] where child < items.count && items[child].0 < items[smallest].0 {
                    smallest = child
                }
                if smallest == parent { break }
                items.swapAt(parent, smallest)
                parent = smallest
            }
        }
        return top
    }
}

let fileContent = readLines().map { Array($0.utf8) }
let numRows = fileContent.count
let numCols = fileContent[0].count
let directions = [(0, 1), (1, 0), (0, -1), (-1, 0)]
let inf = Int.max

func stateId(_ x: Int, _ y: Int, _ direction: Int) -> Int {
    return (x * numCols + y) * 4 + direction
}

// Cheapest cost of every (tile, facing) state from the sources. When searching
// backwards from E, moves go against the facing direction.
func stateCosts(_ sources: [Int], _ backwards: Bool) -> [Int] {
    var costs = Array(repeating: inf, count: numRows * numCols * 4)
    var queue = Heap()
    for source in sources { queue.push((0, source)) }
    while !queue.isEmpty {
        let (score, state) = queue.pop()
        if costs[state] != inf { continue }
        costs[state] = score

        let direction = state % 4
        let x = state / 4 / numCols
        let y = state / 4 % numCols

        // Moving one step, or turning 90 degrees on the spot
        let step = backwards ? -1 : 1
        let nx = x + step * directions[direction].0
        let ny = y + step * directions[direction].1
        if fileContent[nx][ny] != UInt8(ascii: "#") { queue.push((score + 1, stateId(nx, ny, direction))) }
        queue.push((score + 1000, stateId(x, y, (direction + 1) % 4)))
        queue.push((score + 1000, stateId(x, y, (direction + 3) % 4)))
    }
    return costs
}

var startPos = (0, 0)
var endPos = (0, 0)
for (x, line) in fileContent.enumerated() {
    for (y, char) in line.enumerated() {
        if char == UInt8(ascii: "E") {
            endPos = (x, y)
        } else if char == UInt8(ascii: "S") {
            startPos = (x, y)
        }
    }
}

let fromStart = stateCosts([stateId(startPos.0, startPos.1, 0)], false)
let fromEnd = stateCosts((0..<4).map { stateId(endPos.0, endPos.1, $0) }, true)

let bestScore = (0..<4).map { fromStart[stateId(endPos.0, endPos.1, $0)] }.min()!
print("Part 1 res: \(bestScore)")

// A state is on a best path when the cheapest way from S to it plus the
// cheapest way from it to E adds up to the best score
var part2Res = 0
for x in 0..<numRows {
    for y in 0..<numCols {
        let onBestPath = (0..<4).contains { direction in
            let id = stateId(x, y, direction)
            return fromStart[id] != inf && fromEnd[id] != inf && fromStart[id] + fromEnd[id] == bestScore
        }
        if onBestPath { part2Res += 1 }
    }
}
print("Part 2 res: \(part2Res)")
