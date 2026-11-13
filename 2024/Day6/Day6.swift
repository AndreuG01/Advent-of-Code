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

let fileContent = readLines().map { Array($0.utf8) }
let directions = [(0, -1), (1, 0), (0, 1), (-1, 0)]
let boundsY = fileContent.count - 1
let boundsX = fileContent[0].count - 1
let wall = UInt8(ascii: "#")

var startX = 0
var startY = 0
for (i, line) in fileContent.enumerated() {
    if let found = line.firstIndex(of: UInt8(ascii: "^")) {
        startY = i
        startX = found
    }
}

func cell(_ x: Int, _ y: Int) -> Int {
    return y * (boundsX + 1) + x
}

func getsStuck(_ extra: Int) -> Bool {
    var x = startX
    var y = startY
    var dirIdx = 0
    // Remembering the state only when the guard turns is enough to spot a loop
    var turns = Set<Int>()
    while true {
        let (dx, dy) = directions[dirIdx]
        let nx = x + dx
        let ny = y + dy
        if nx < 0 || nx > boundsX || ny < 0 || ny > boundsY { return false }
        if fileContent[ny][nx] == wall || cell(nx, ny) == extra {
            if !turns.insert(cell(x, y) * 4 + dirIdx).inserted { return true }
            dirIdx = (dirIdx + 1) % 4
        } else {
            x = nx
            y = ny
        }
    }
}

var visited: Set<Int> = [cell(startX, startY)]
var x = startX
var y = startY
var dirIdx = 0
while true {
    let (dx, dy) = directions[dirIdx]
    let nx = x + dx
    let ny = y + dy
    if nx < 0 || nx > boundsX || ny < 0 || ny > boundsY { break }
    if fileContent[ny][nx] == wall {
        dirIdx = (dirIdx + 1) % 4
    } else {
        x = nx
        y = ny
        visited.insert(cell(x, y))
    }
}
print("Part 1 res: \(visited.count)")

// Part 2: an extra obstruction only changes the route if the guard would
// walk into it, so the only candidates are the cells of the original route.
var part2Res = 0
for candidate in visited where candidate != cell(startX, startY) && getsStuck(candidate) {
    part2Res += 1
}
print("Part 2 res: \(part2Res)")
