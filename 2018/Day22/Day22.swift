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

struct State: Hashable {
    let x: Int
    let y: Int
    let tool: Int
}

// Swift has no priority queue, so this is a small binary heap on the time
struct Heap {
    var items: [(Int, State)] = []

    mutating func push(_ item: (Int, State)) {
        items.append(item)
        var i = items.count - 1
        while i > 0 && items[(i - 1) / 2].0 > items[i].0 {
            items.swapAt(i, (i - 1) / 2)
            i = (i - 1) / 2
        }
    }

    mutating func pop() -> (Int, State)? {
        if items.isEmpty { return nil }
        items.swapAt(0, items.count - 1)
        let top = items.removeLast()
        var i = 0
        while true {
            var smallest = i
            for child in [2 * i + 1, 2 * i + 2] where child < items.count && items[child].0 < items[smallest].0 {
                smallest = child
            }
            if smallest == i { break }
            items.swapAt(i, smallest)
            i = smallest
        }
        return top
    }
}

let numbers = numbersIn(readText())
let (depth, targetX, targetY) = (numbers[0], numbers[1], numbers[2])

// Each region type forbids the tool with its same number
let torch = 1

var erosionLevels: [[Int]: Int] = [:]

func erosion(_ x: Int, _ y: Int) -> Int {
    if let level = erosionLevels[[x, y]] { return level }
    var geologic = 0
    if (x == 0 && y == 0) || (x == targetX && y == targetY) {
        geologic = 0
    } else if y == 0 {
        geologic = x * 16807
    } else if x == 0 {
        geologic = y * 48271
    } else {
        geologic = erosion(x - 1, y) * erosion(x, y - 1)
    }
    let level = (geologic + depth) % 20183
    erosionLevels[[x, y]] = level
    return level
}

func region(_ x: Int, _ y: Int) -> Int {
    return erosion(x, y) % 3
}

// Build the map row by row, so the recursion above stays shallow
var part1Res = 0
for y in 0...targetY {
    for x in 0...targetX {
        part1Res += region(x, y)
    }
}

// Dijkstra over (x, y, tool)
let start = State(x: 0, y: 0, tool: torch)
let goal = State(x: targetX, y: targetY, tool: torch)
var times = [start: 0]
var queue = Heap()
queue.push((0, start))
var part2Res = 0
while let (time, state) = queue.pop() {
    if state == goal {
        part2Res = time
        break
    }
    if time > times[state]! { continue }

    let (x, y, tool) = (state.x, state.y, state.tool)
    // Change to the other tool allowed here
    var moves = [(time + 7, State(x: x, y: y, tool: 3 - region(x, y) - tool))]
    for (nx, ny) in [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)] {
        if nx >= 0 && ny >= 0 && region(nx, ny) != tool {
            moves.append((time + 1, State(x: nx, y: ny, tool: tool)))
        }
    }

    for (newTime, newState) in moves {
        if newTime < times[newState] ?? Int.max {
            times[newState] = newTime
            queue.push((newTime, newState))
        }
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
