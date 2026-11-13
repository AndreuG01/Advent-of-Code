import Foundation

func inputPath() -> String {
    return CommandLine.arguments[1]
}

func readText() -> String {
    let text = try! String(contentsOfFile: inputPath(), encoding: .utf8)
    var end = text.endIndex
    while end > text.startIndex && text[text.index(before: end)].isWhitespace {
        end = text.index(before: end)
    }
    return String(text[..<end])
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

// Every integer in a line, with its sign when it has one
func numbersIn(_ line: String) -> [Int] {
    let chars = Array(line.utf8)
    var numbers: [Int] = []
    var i = 0
    func isDigit(_ c: UInt8) -> Bool { return c >= 48 && c <= 57 }
    while i < chars.count {
        let negative = chars[i] == 45 && i + 1 < chars.count && isDigit(chars[i + 1])
        if isDigit(chars[i]) || negative {
            var end = i + (negative ? 1 : 0)
            var value = 0
            while end < chars.count && isDigit(chars[end]) {
                value = value * 10 + Int(chars[end]) - 48
                end += 1
            }
            numbers.append(negative ? -value : value)
            i = end
        } else {
            i += 1
        }
    }
    return numbers
}

struct Cube {
    let bots: Int
    let distance: Int
    let size: Int
    let x: Int
    let y: Int
    let z: Int

    // Most bots first, then the closest to the origin, then the smallest
    func before(_ other: Cube) -> Bool {
        return (-bots, distance, size) < (-other.bots, other.distance, other.size)
    }
}

// Swift has no priority queue, so this is a small binary heap
struct Heap {
    var items: [Cube] = []

    mutating func push(_ item: Cube) {
        items.append(item)
        var i = items.count - 1
        while i > 0 && items[i].before(items[(i - 1) / 2]) {
            items.swapAt(i, (i - 1) / 2)
            i = (i - 1) / 2
        }
    }

    mutating func pop() -> Cube? {
        if items.isEmpty { return nil }
        items.swapAt(0, items.count - 1)
        let top = items.removeLast()
        var i = 0
        while true {
            var first = i
            for child in [2 * i + 1, 2 * i + 2] where child < items.count && items[child].before(items[first]) {
                first = child
            }
            if first == i { break }
            items.swapAt(i, first)
            i = first
        }
        return top
    }
}

// e.g. "pos=<0,0,0>, r=4" -> (0, 0, 0, 4)
let bots = readLines().map { numbersIn($0) }

let strongest = bots.max { $0[3] < $1[3] }!
let part1Res = bots.filter { bot in
    (0..<3).map { abs(bot[$0] - strongest[$0]) }.reduce(0, +) <= strongest[3]
}.count

// Distance from a value to the range [low, low + size - 1]
func axisDistance(_ value: Int, _ low: Int, _ size: Int) -> Int {
    if value < low { return low - value }
    if value > low + size - 1 { return value - (low + size - 1) }
    return 0
}

func makeCube(_ x: Int, _ y: Int, _ z: Int, _ size: Int) -> Cube {
    // Bots that reach at least one point of the cube
    var count = 0
    for bot in bots {
        if axisDistance(bot[0], x, size) + axisDistance(bot[1], y, size) + axisDistance(bot[2], z, size) <= bot[3] {
            count += 1
        }
    }
    let distance = axisDistance(0, x, size) + axisDistance(0, y, size) + axisDistance(0, z, size)
    return Cube(bots: count, distance: distance, size: size, x: x, y: y, z: z)
}

// A cube big enough for everything, split in 8 again and again. The queue
// always takes the cube that could hold the most bots, so the first single
// point to come out is the best one
let largest = bots.flatMap { $0 }.map { abs($0) }.max()!
var size = 1
while size <= largest { size *= 2 }
let corner = -size
size *= 2

var queue = Heap()
queue.push(makeCube(corner, corner, corner, size))

var part2Res = 0
while let cube = queue.pop() {
    if cube.size == 1 {
        part2Res = cube.distance
        break
    }

    let half = cube.size / 2
    for dx in [0, half] {
        for dy in [0, half] {
            for dz in [0, half] {
                queue.push(makeCube(cube.x + dx, cube.y + dy, cube.z + dz, half))
            }
        }
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
