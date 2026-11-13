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

struct Edge {
    let key: Int
    let distance: Int
    let doors: Int
}

struct State: Hashable {
    let places: [Int]
    let keys: Int
}

// Swift has no priority queue, so a small binary heap ordered by steps
struct Heap {
    var items: [(steps: Int, state: State)] = []

    mutating func push(_ item: (steps: Int, state: State)) {
        items.append(item)
        var child = items.count - 1
        while child > 0 {
            let parent = (child - 1) / 2
            if items[parent].steps <= items[child].steps { break }
            items.swapAt(parent, child)
            child = parent
        }
    }

    mutating func pop() -> (steps: Int, state: State)? {
        if items.isEmpty { return nil }
        items.swapAt(0, items.count - 1)
        let top = items.removeLast()
        var parent = 0
        while true {
            var smallest = parent
            for child in [2 * parent + 1, 2 * parent + 2] where child < items.count && items[child].steps < items[smallest].steps {
                smallest = child
            }
            if smallest == parent { break }
            items.swapAt(parent, smallest)
            parent = smallest
        }
        return top
    }
}

let upperA = Int(UInt8(ascii: "A"))
let lowerA = Int(UInt8(ascii: "a"))

func isDoor(_ char: Int) -> Bool {
    return upperA <= char && char < upperA + 26
}

func isKey(_ char: Int) -> Bool {
    return lowerA <= char && char < lowerA + 26
}

func edgesFrom(_ grid: [[Int]], _ start: Point) -> [Edge] {
    // One edge per key: steps to the key, doors in the way as a bit mask
    var edges: [Edge] = []
    var seen: Set<Point> = [start]
    var queue = [(start, 0, 0)]
    var next = 0
    while next < queue.count {
        let (point, steps, doors) = queue[next]
        next += 1
        for (dx, dy) in [(1, 0), (-1, 0), (0, 1), (0, -1)] {
            let neighbour = Point(x: point.x + dx, y: point.y + dy)
            let char = grid[neighbour.y][neighbour.x]
            if char == Int(UInt8(ascii: "#")) || seen.contains(neighbour) { continue }
            seen.insert(neighbour)
            var newDoors = doors
            if isDoor(char) { newDoors |= 1 << (char - upperA) }
            if isKey(char) { edges.append(Edge(key: char - lowerA, distance: steps + 1, doors: newDoors)) }
            queue.append((neighbour, steps + 1, newDoors))
        }
    }
    return edges
}

func shortestPath(_ grid: [[Int]]) -> Int {
    // Places 0 to 25 are the keys, and the robots start at 26 and above
    var edges: [Int: [Edge]] = [:]
    var robots: [Int] = []
    var allKeys = 0
    for y in 0..<grid.count {
        for x in 0..<grid[y].count {
            let char = grid[y][x]
            if char == Int(UInt8(ascii: "@")) {
                let name = 26 + robots.count
                robots.append(name)
                edges[name] = edgesFrom(grid, Point(x: x, y: y))
            } else if isKey(char) {
                allKeys |= 1 << (char - lowerA)
                edges[char - lowerA] = edgesFrom(grid, Point(x: x, y: y))
            }
        }
    }

    // Dijkstra over (where every robot is, which keys we have)
    let start = State(places: robots, keys: 0)
    var queue = Heap()
    queue.push((0, start))
    var best = [start: 0]
    while let (steps, state) = queue.pop() {
        if state.keys == allKeys { return steps }
        if steps > best[state]! { continue }
        for i in 0..<state.places.count {
            for edge in edges[state.places[i]]! {
                let bit = 1 << edge.key
                if state.keys & bit != 0 || edge.doors & ~state.keys != 0 { continue }
                var newPlaces = state.places
                newPlaces[i] = edge.key
                let newState = State(places: newPlaces, keys: state.keys | bit)
                let total = steps + edge.distance
                if total < best[newState] ?? Int.max {
                    best[newState] = total
                    queue.push((total, newState))
                }
            }
        }
    }
    return 0
}

var grid = readLines().map { $0.utf8.map { Int($0) } }
let part1Res = shortestPath(grid)
var part2Res = 0

// Part 2 splits the entrance in four, if the 3x3 around it is open
var entrances: [Point] = []
for y in 0..<grid.count {
    for x in 0..<grid[y].count where grid[y][x] == Int(UInt8(ascii: "@")) {
        entrances.append(Point(x: x, y: y))
    }
}
let entrance = entrances[0]
var openAround = 0
for dy in -1...1 {
    for dx in -1...1 where grid[entrance.y + dy][entrance.x + dx] == Int(UInt8(ascii: ".")) {
        openAround += 1
    }
}
if entrances.count == 1 && openAround == 8 {
    for dy in -1...1 {
        for dx in -1...1 {
            grid[entrance.y + dy][entrance.x + dx] = Int(UInt8(ascii: dx != 0 && dy != 0 ? "@" : "#"))
        }
    }
    part2Res = shortestPath(grid)
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
