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

func permutations(_ items: [Character]) -> [[Character]] {
    if items.count <= 1 { return [items] }
    var result: [[Character]] = []
    for i in 0..<items.count {
        var rest = items
        let first = rest.remove(at: i)
        for order in permutations(rest) {
            result.append([first] + order)
        }
    }
    return result
}

let grid = readLines().map { Array($0) }

var locations: [Character: Point] = [:]
for (y, line) in grid.enumerated() {
    for (x, char) in line.enumerated() where char.isNumber {
        locations[char] = Point(x: x, y: y)
    }
}

func distancesFrom(_ start: Point) -> [Point: Int] {
    var steps = [start: 0]
    var queue = [start]
    var head = 0
    while head < queue.count {
        let place = queue[head]
        head += 1
        for (dx, dy) in [(1, 0), (-1, 0), (0, 1), (0, -1)] {
            let new = Point(x: place.x + dx, y: place.y + dy)
            if grid[new.y][new.x] != "#" && steps[new] == nil {
                steps[new] = steps[place]! + 1
                queue.append(new)
            }
        }
    }
    return steps
}

// Walk the maze once per location, and the rest is the travelling salesman
// problem with only a few places
var distances: [Character: [Character: Int]] = [:]
for (name, position) in locations {
    let steps = distancesFrom(position)
    distances[name] = locations.mapValues { steps[$0]! }
}

var part1Res = Int.max
var part2Res = Int.max
for order in permutations(locations.keys.filter { $0 != "0" }) {
    let route: [Character] = ["0"] + order
    var length = 0
    for i in 0..<(route.count - 1) {
        length += distances[route[i]]![route[i + 1]]!
    }
    part1Res = min(part1Res, length)
    part2Res = min(part2Res, length + distances[route.last!]!["0"]!)
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
