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

let computers = (0..<50).map { _ in Intcode(program) }
for (address, computer) in computers.enumerated() {
    computer.inputs.append(address)
}

var part1Res = 0
var part2Res = 0
var nat: (x: Int, y: Int)? = nil
var lastY: Int? = nil
while part2Res == 0 {
    var idle = true
    for computer in computers {
        if computer.hasInput {
            idle = false
        } else {
            computer.inputs.append(-1)
        }
        computer.run()
        for i in stride(from: 0, to: computer.outputs.count, by: 3) {
            idle = false
            let destination = computer.outputs[i], x = computer.outputs[i + 1], y = computer.outputs[i + 2]
            if destination == 255 {
                if nat == nil { part1Res = y }
                nat = (x, y)
            } else {
                computers[destination].inputs.append(contentsOf: [x, y])
            }
        }
        computer.outputs = []
    }

    if idle, let packet = nat {
        if packet.y == lastY { part2Res = packet.y }
        lastY = packet.y
        computers[0].inputs.append(contentsOf: [packet.x, packet.y])
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
