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

var connections: [String: Set<String>] = [:]
var cliques: [Set<String>] = []

// Bron-Kerbosch builds every maximal group by extending the current one with
// candidates connected to all its members. Picking a pivot avoids trying
// candidates that would only lead to groups already found through the pivot.
func bronKerbosch(_ group: Set<String>, _ startCandidates: Set<String>, _ startExcluded: Set<String>) {
    if startCandidates.isEmpty && startExcluded.isEmpty {
        cliques.append(group)
        return
    }
    var candidates = startCandidates
    var excluded = startExcluded
    let pivot = candidates.union(excluded).max { a, b in
        connections[a]!.intersection(candidates).count < connections[b]!.intersection(candidates).count
    }!
    for node in candidates.subtracting(connections[pivot]!) {
        bronKerbosch(group.union([node]), candidates.intersection(connections[node]!), excluded.intersection(connections[node]!))
        candidates.remove(node)
        excluded.insert(node)
    }
}

let fileContent = readLines()

for line in fileContent {
    let parts = words(line, "-")
    connections[parts[0], default: []].insert(parts[1])
    connections[parts[1], default: []].insert(parts[0])
}

// For every computer, any two of its neighbours that are also connected to
// each other form a triangle with it. Only looking at triangles in
// alphabetical order removes the duplicates found from each of the three corners.
var part1Res = 0
for (computer, neighbours) in connections {
    for a in neighbours where computer < a {
        for b in neighbours where a < b && connections[a]!.contains(b) {
            if [computer, a, b].contains(where: { $0.hasPrefix("t") }) { part1Res += 1 }
        }
    }
}
print("Part 1 res: \(part1Res)")

// Part 2: the LAN party is the largest group where everyone is connected to
// everyone else (the maximum clique)
bronKerbosch([], Set(connections.keys), [])
let lanParty = cliques.max { $0.count < $1.count }!

let part2Res = lanParty.sorted().joined(separator: ",")
print("Part 2 res: \(part2Res)")
