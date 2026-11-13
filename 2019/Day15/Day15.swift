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

func parseProgram(_ text: String) -> [Int] {
    return text.split(separator: ",").map { Int($0)! }
}

final class Intcode {
    var memory: [Int]
    var ip = 0
    var base = 0
    var inputs: [Int] = []
    var nextInput = 0
    var outputs: [Int] = []
    var halted = false

    init(_ program: [Int]) {
        memory = program
    }

    var hasInput: Bool {
        return nextInput < inputs.count
    }

    func get(_ address: Int) -> Int {
        return address < memory.count ? memory[address] : 0
    }

    func set(_ address: Int, _ value: Int) {
        if address >= memory.count {
            memory.append(contentsOf: [Int](repeating: 0, count: address + 1 - memory.count))
        }
        memory[address] = value
    }

    func address(_ offset: Int) -> Int {
        // The digits above the opcode give the mode of each parameter
        let powers = [1, 10, 100, 1000, 10000]
        let mode = get(ip) / powers[offset + 1] % 10
        if mode == 0 { return get(ip + offset) }
        if mode == 1 { return ip + offset }
        return base + get(ip + offset)
    }

    func run() {
        // Runs until the program halts, or until it needs an input it doesn't have
        while true {
            let opcode = get(ip) % 100
            if opcode == 99 {
                halted = true
                return
            }
            if opcode == 3 && !hasInput { return }
            switch opcode {
            case 1, 2, 7, 8:
                let a = get(address(1))
                let b = get(address(2))
                var value: Int
                if opcode == 1 {
                    value = a + b
                } else if opcode == 2 {
                    value = a * b
                } else if opcode == 7 {
                    value = a < b ? 1 : 0
                } else {
                    value = a == b ? 1 : 0
                }
                set(address(3), value)
                ip += 4
            case 3:
                set(address(1), inputs[nextInput])
                nextInput += 1
                ip += 2
            case 4:
                outputs.append(get(address(1)))
                ip += 2
            case 5, 6:
                let condition = get(address(1)) != 0
                if condition == (opcode == 5) {
                    ip = get(address(2))
                } else {
                    ip += 3
                }
            default:
                base += get(address(1))
                ip += 2
            }
        }
    }
}

struct Point: Hashable {
    let x: Int
    let y: Int
}

let moves = [(1, 0, -1), (2, 0, 1), (3, -1, 0), (4, 1, 0)]
let opposite = [1: 2, 2: 1, 3: 4, 4: 3]

let droid = Intcode(parseProgram(readText()))
var openCells: Set<Point> = [Point(x: 0, y: 0)]
var oxygen = Point(x: 0, y: 0)

func send(_ command: Int) -> Int {
    droid.inputs.append(command)
    droid.run()
    return droid.outputs.last!
}

func explore(_ x: Int, _ y: Int) {
    // Depth first, walking back after every open cell, to know the whole map
    for (command, dx, dy) in moves {
        let cell = Point(x: x + dx, y: y + dy)
        if openCells.contains(cell) { continue }
        let status = send(command)
        if status == 0 { continue }
        openCells.insert(cell)
        if status == 2 { oxygen = cell }
        explore(cell.x, cell.y)
        _ = send(opposite[command]!)
    }
}

func distancesFrom(_ start: Point) -> [Point: Int] {
    var distances = [start: 0]
    var queue = [start]
    var next = 0
    while next < queue.count {
        let current = queue[next]
        next += 1
        for (_, dx, dy) in moves {
            let cell = Point(x: current.x + dx, y: current.y + dy)
            if openCells.contains(cell) && distances[cell] == nil {
                distances[cell] = distances[current]! + 1
                queue.append(cell)
            }
        }
    }
    return distances
}

explore(0, 0)
let part1Res = distancesFrom(Point(x: 0, y: 0))[oxygen]!
let part2Res = distancesFrom(oxygen).values.max()!

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
