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

let favourite = Int(readText())!

func isOpen(_ x: Int, _ y: Int) -> Bool {
    let number = x * x + 3 * x + 2 * x * y + y + y * y + favourite
    return number.nonzeroBitCount % 2 == 0
}

var part1Res = 0

// The example walks to another place
let target = inputPath().contains("example") ? Point(x: 7, y: 4) : Point(x: 31, y: 39)

var steps = [Point(x: 1, y: 1): 0]
var queue = [Point(x: 1, y: 1)]
var head = 0
while head < queue.count {
    let place = queue[head]
    head += 1
    let distance = steps[place]!
    if place == target {
        part1Res = distance
    }
    // Stop once the target is found and every place within 50 steps is seen
    if part1Res != 0 && distance > 50 {
        break
    }
    for (dx, dy) in [(1, 0), (-1, 0), (0, 1), (0, -1)] {
        let new = Point(x: place.x + dx, y: place.y + dy)
        if new.x >= 0 && new.y >= 0 && steps[new] == nil && isOpen(new.x, new.y) {
            steps[new] = distance + 1
            queue.append(new)
        }
    }
}

let part2Res = steps.values.filter { $0 <= 50 }.count

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
