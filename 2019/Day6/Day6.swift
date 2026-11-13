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

// parents[x] = the object that x orbits
var parents: [String: String] = [:]
for line in readLines() {
    let parts = line.split(separator: ")").map(String.init)
    parents[parts[1]] = parts[0]
}

func pathToCom(_ start: String) -> [String] {
    var path: [String] = []
    var name = start
    while let parent = parents[name] {
        name = parent
        path.append(name)
    }
    return path
}

var part1Res = 0
var part2Res = 0
for name in parents.keys {
    part1Res += pathToCom(name).count
}

// The transfers go up to the first common object and back down
if parents["YOU"] != nil && parents["SAN"] != nil {
    let you = Set(pathToCom("YOU"))
    let santa = Set(pathToCom("SAN"))
    part2Res = you.symmetricDifference(santa).count
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
