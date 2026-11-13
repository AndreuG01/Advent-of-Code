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

func gcd(_ a: Int, _ b: Int) -> Int {
    return b == 0 ? a : gcd(b, a % b)
}

func stepAxis(_ position: inout [Int], _ velocity: inout [Int]) {
    for i in 0..<position.count {
        for j in 0..<position.count {
            if position[i] < position[j] {
                velocity[i] += 1
            } else if position[i] > position[j] {
                velocity[i] -= 1
            }
        }
    }
    for i in 0..<position.count {
        position[i] += velocity[i]
    }
}

func numbers(_ line: String) -> [Int] {
    return line.split { !$0.isNumber && $0 != "-" }.map { Int($0)! }
}

let positions = readLines().map(numbers)

func axisPeriod(_ axis: Int) -> Int {
    // Every step can be undone, so the first repeated state is the initial one
    var position = positions.map { $0[axis] }
    var velocity = [Int](repeating: 0, count: position.count)
    let start = position
    var steps = 0
    while true {
        stepAxis(&position, &velocity)
        steps += 1
        if position == start && velocity.allSatisfy({ $0 == 0 }) {
            return steps
        }
    }
}

// The axes don't depend on each other
var moved = positions
var velocities = positions.map { _ in [0, 0, 0] }
for axis in 0..<3 {
    var position = moved.map { $0[axis] }
    var velocity = [Int](repeating: 0, count: position.count)
    for _ in 0..<1000 {
        stepAxis(&position, &velocity)
    }
    for i in 0..<moved.count {
        moved[i][axis] = position[i]
        velocities[i][axis] = velocity[i]
    }
}
var part1Res = 0
for i in 0..<moved.count {
    let potential = moved[i].reduce(0) { $0 + abs($1) }
    let kinetic = velocities[i].reduce(0) { $0 + abs($1) }
    part1Res += potential * kinetic
}

var part2Res = 1
for axis in 0..<3 {
    let period = axisPeriod(axis)
    part2Res = part2Res / gcd(part2Res, period) * period
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
