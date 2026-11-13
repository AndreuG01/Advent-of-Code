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

var graph: [String: [String]] = [:]
for line in readLines() {
    let content = words(line, "-")
    graph[content[0], default: []].append(content[1])
    graph[content[1], default: []].append(content[0])
}

// Depth first search. visitedSmall has the small caves of the current path.
func countPaths(_ node: String, _ visitedSmall: inout Set<String>, _ canRepeat: Bool) -> Int {
    if node == "end" { return 1 }

    var paths = 0
    for child in graph[node]! {
        if child == "start" { continue }
        if child == child.uppercased() {
            paths += countPaths(child, &visitedSmall, canRepeat)
        } else if !visitedSmall.contains(child) {
            visitedSmall.insert(child)
            paths += countPaths(child, &visitedSmall, canRepeat)
            visitedSmall.remove(child)
        } else if canRepeat {
            // Second visit to this small cave: it stays in visitedSmall and no more repeats are allowed
            paths += countPaths(child, &visitedSmall, false)
        }
    }
    return paths
}

var visitedSmall: Set<String> = []
let part1Res = countPaths("start", &visitedSmall, false)
let part2Res = countPaths("start", &visitedSmall, true)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
