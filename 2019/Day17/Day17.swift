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

let program = parseProgram(readText())

let camera = Intcode(program)
camera.run()
let text = String(decoding: camera.outputs.map { UInt8($0) }, as: UTF8.self)
let view = text.split(separator: "\n").map { Array($0.utf8) }
let dot = UInt8(ascii: ".")

func isScaffold(_ x: Int, _ y: Int) -> Bool {
    return 0 <= y && y < view.count && 0 <= x && x < view[y].count && view[y][x] != dot
}

var part1Res = 0
for y in 0..<view.count {
    for x in 0..<view[y].count {
        if isScaffold(x, y) && isScaffold(x + 1, y) && isScaffold(x - 1, y) && isScaffold(x, y + 1) && isScaffold(x, y - 1) {
            part1Res += x * y
        }
    }
}

func findPath() -> [String] {
    // Walk straight for as long as possible, then turn to the only way left
    var x = 0, y = 0
    for row in 0..<view.count {
        for column in 0..<view[row].count where view[row][column] == UInt8(ascii: "^") {
            x = column
            y = row
        }
    }
    var dx = 0, dy = -1
    var path: [String] = []
    while true {
        // y grows downwards
        let left = (dy, -dx)
        let right = (-dy, dx)
        var turn = ""
        if isScaffold(x + left.0, y + left.1) {
            turn = "L"
            (dx, dy) = left
        } else if isScaffold(x + right.0, y + right.1) {
            turn = "R"
            (dx, dy) = right
        } else {
            return path
        }
        var steps = 0
        while isScaffold(x + dx, y + dy) {
            x += dx
            y += dy
            steps += 1
        }
        path.append("\(turn),\(steps)")
    }
}

let names = ["A", "B", "C"]

func compress(_ path: [String], _ position: Int, _ routine: [String], _ functions: [[String]]) -> ([String], [[String]])? {
    // Tries every way of splitting the path in at most 3 functions of 20 characters
    if position == path.count { return (routine, functions) }
    if routine.count == 10 { return nil }
    for (i, function) in functions.enumerated() {
        let end = position + function.count
        if end <= path.count && Array(path[position..<end]) == function {
            if let found = compress(path, end, routine + [names[i]], functions) {
                return found
            }
        }
    }
    if functions.count < 3 {
        var end = position + 1
        while end <= path.count {
            let function = Array(path[position..<end])
            if function.joined(separator: ",").count > 20 { break }
            if let found = compress(path, end, routine + [names[functions.count]], functions + [function]) {
                return found
            }
            end += 1
        }
    }
    return nil
}

let (routine, functions) = compress(findPath(), 0, [], [])!
let lines = [routine.joined(separator: ",")] + functions.map { $0.joined(separator: ",") } + ["n"]

let robot = Intcode(program)
robot.memory[0] = 2
robot.inputs.append(contentsOf: (lines.joined(separator: "\n") + "\n").utf8.map { Int($0) })
robot.run()
let part2Res = robot.outputs.last!

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
