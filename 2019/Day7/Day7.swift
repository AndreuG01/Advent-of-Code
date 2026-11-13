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

func permutations(_ items: [Int]) -> [[Int]] {
    if items.count <= 1 { return [items] }
    var result: [[Int]] = []
    for i in 0..<items.count {
        var rest = items
        let first = rest.remove(at: i)
        for order in permutations(rest) {
            result.append([first] + order)
        }
    }
    return result
}

func amplify(_ phases: [Int]) -> Int {
    let amplifiers = phases.map { _ in Intcode(program) }
    for (amplifier, phase) in zip(amplifiers, phases) {
        amplifier.inputs.append(phase)
    }

    // With phases 5 to 9 the last output goes back to the first amplifier
    // until they halt. With 0 to 4 they halt on the first round
    var signal = 0
    while !amplifiers.last!.halted {
        for amplifier in amplifiers {
            amplifier.inputs.append(signal)
            amplifier.run()
            signal = amplifier.outputs.last!
        }
    }
    return signal
}

let part1Res = permutations([0, 1, 2, 3, 4]).map(amplify).max()!
let part2Res = permutations([5, 6, 7, 8, 9]).map(amplify).max()!

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
