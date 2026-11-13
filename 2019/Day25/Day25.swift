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

// Taking any of these ends the game
let dangerous: Set<String> = ["infinite loop", "molten lava", "photons", "giant electromagnet", "escape pod"]
let opposite = ["north": "south", "south": "north", "east": "west", "west": "east"]

let droid = Intcode(parseProgram(readText()))

func send(_ command: String = "") -> String {
    if !command.isEmpty {
        droid.inputs.append(contentsOf: (command + "\n").utf8.map { Int($0) })
    }
    droid.run()
    let text = String(decoding: droid.outputs.map { UInt8($0) }, as: UTF8.self)
    droid.outputs = []
    return text
}

func parseRoom(_ text: String) -> (name: String, doors: [String], items: [String]) {
    var name = ""
    var doors: [String] = []
    var items: [String] = []
    var inItems = false
    for part in text.split(separator: "\n") {
        let line = String(part)
        if line.hasPrefix("== ") {
            name = String(line.dropFirst(3).dropLast(3))
        } else if line == "Doors here lead:" {
            inItems = false
        } else if line == "Items here:" {
            inItems = true
        } else if line.hasPrefix("- ") {
            if inItems {
                items.append(String(line.dropFirst(2)))
            } else {
                doors.append(String(line.dropFirst(2)))
            }
        }
    }
    return (name, doors, items)
}

var visited: Set<String> = []
var carried: [String] = []
var checkpointPath: [String] = []
var floorDirection = ""

func explore(_ text: String, _ path: [String]) {
    // Walks every room picking up everything safe, and comes back
    let room = parseRoom(text)
    visited.insert(room.name)
    for item in room.items where !dangerous.contains(item) {
        _ = send("take \(item)")
        carried.append(item)
    }
    if room.name == "Security Checkpoint" {
        // The only door that isn't the way back goes to the floor that weighs us
        checkpointPath = path
        floorDirection = room.doors.first { $0 != opposite[path.last!]! }!
        return
    }
    for door in room.doors {
        if let last = path.last, door == opposite[last]! { continue }
        let nextRoom = send(door)
        if !visited.contains(parseRoom(nextRoom).name) {
            explore(nextRoom, path + [door])
        }
        _ = send(opposite[door]!)
    }
}

explore(send(), [])
for direction in checkpointPath {
    _ = send(direction)
}

// Try every combination of items on the floor
for item in carried {
    _ = send("drop \(item)")
}
var part1Res = "0"
var holding = 0
for combination in 0..<(1 << carried.count) {
    for (i, item) in carried.enumerated() {
        let wanted = combination >> i & 1 == 1
        let held = holding >> i & 1 == 1
        if held && !wanted { _ = send("drop \(item)") }
        if wanted && !held { _ = send("take \(item)") }
    }
    holding = combination
    let text = send(floorDirection)
    if let found = text.range(of: "typing ") {
        part1Res = String(text[found.upperBound...].prefix { $0.isNumber })
        break
    }
}

// Part 2 has no puzzle: its star only needs the other 49 stars
print("Part 1 res: \(part1Res)")
print("Part 2 res: Merry Christmas")
