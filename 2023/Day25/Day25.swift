import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

struct Wire: Hashable {
    let from: String
    let to: String
}

var graph: [String: Set<String>] = [:]
for line in readLines() {
    let parts = line.split(separator: ":").map(String.init)
    for other in parts[1].split(separator: " ").map(String.init) {
        graph[parts[0], default: []].insert(other)
        graph[other, default: []].insert(parts[0])
    }
}

// Shortest path that respects the wires already used in that direction
func findPath(_ source: String, _ target: String, _ used: Set<Wire>) -> [String: String] {
    var previous = [source: ""]
    var queue = [source]
    var head = 0
    while head < queue.count {
        let curr = queue[head]
        head += 1
        if curr == target { break }
        for neighbour in graph[curr]!.sorted() {
            if previous[neighbour] == nil && !used.contains(Wire(from: curr, to: neighbour)) {
                previous[neighbour] = curr
                queue.append(neighbour)
            }
        }
    }
    return previous
}

// Maximum flow with wires of capacity 1. If only 3 paths exist, source and target
// are on different sides of the cut, and the last search can only see the group
// of the source
func groupSize(_ source: String, _ target: String) -> Int? {
    var used = Set<Wire>()
    for _ in 0..<3 {
        let previous = findPath(source, target, used)
        var curr = target
        while previous[curr]! != "" {
            let before = previous[curr]!
            // Going back cancels the flow
            if used.remove(Wire(from: curr, to: before)) == nil {
                used.insert(Wire(from: before, to: curr))
            }
            curr = before
        }
    }

    let reached = findPath(source, target, used)
    return reached[target] != nil ? nil : reached.count
}

var part1Res = 0
let part2Res = 0

let names = graph.keys.sorted()
for target in names[1...] {
    if let size = groupSize(names[0], target) {
        part1Res = size * (names.count - size)
        break
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
