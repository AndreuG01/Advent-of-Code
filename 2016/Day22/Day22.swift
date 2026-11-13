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

struct Point: Hashable {
    var x: Int
    var y: Int
}

struct State: Hashable {
    var hole: Point
    var data: Point
}

func numbersIn(_ line: String) -> [Int] {
    return line.split { !$0.isNumber }.map { Int($0)! }
}

let fileContent = readLines()

var part1Res = 0
var part2Res = 0

// nodes[(x, y)] = (size, used)
var nodes: [Point: (size: Int, used: Int)] = [:]
for line in fileContent where line.hasPrefix("/dev") {
    // e.g. "/dev/grid/node-x0-y0   10T    8T     2T   80%"
    let numbers = numbersIn(line)
    nodes[Point(x: numbers[0], y: numbers[1])] = (numbers[2], numbers[3])
}

for (a, nodeA) in nodes {
    for (b, nodeB) in nodes where a != b && nodeA.used != 0 && nodeA.used <= nodeB.size - nodeB.used {
        part1Res += 1
    }
}

// Part 2: there's only one empty node, and data can only move into it, so moving
// data is the same as moving the hole. Nodes with more data than the hole's size
// never fit anywhere: they are walls
let empty = nodes.first { $0.value.used == 0 }!.key
let holeSize = nodes[empty]!.size
let goal = Point(x: nodes.keys.filter { $0.y == 0 }.map { $0.x }.max()!, y: 0)

let start = State(hole: empty, data: goal)
var seen: Set<State> = [start]
var queue = [(start, 0)]
var head = 0
while head < queue.count {
    let (state, steps) = queue[head]
    head += 1
    if state.data == Point(x: 0, y: 0) {
        part2Res = steps
        break
    }
    for (dx, dy) in [(1, 0), (-1, 0), (0, 1), (0, -1)] {
        let new = Point(x: state.hole.x + dx, y: state.hole.y + dy)
        if let node = nodes[new], node.used <= holeSize {
            // The data of new goes to the hole: if it's the goal data, it moves too
            let newState = State(hole: new, data: new == state.data ? state.hole : state.data)
            if seen.insert(newState).inserted {
                queue.append((newState, steps + 1))
            }
        }
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
