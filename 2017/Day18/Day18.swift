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

final class Program {
    var registers: [String: Int]
    var position = 0
    var queue: [Int] = []
    var sent = 0

    init(_ programId: Int) {
        registers = ["p": programId]
    }
}

let program = readLines().map { words($0) }

func valueOf(_ registers: [String: Int], _ operand: String) -> Int {
    return Int(operand) ?? registers[operand] ?? 0
}

// set, add, mul and mod work the same in both parts
func arithmetic(_ registers: inout [String: Int], _ name: String, _ x: String, _ y: Int) {
    let value = registers[x] ?? 0
    switch name {
    case "set": registers[x] = y
    case "add": registers[x] = value + y
    case "mul": registers[x] = value * y
    default: registers[x] = (value % y + y) % y
    }
}

func recoverFrequency() -> Int {
    var registers: [String: Int] = [:]
    var position = 0
    var lastSound = 0
    while position >= 0 && position < program.count {
        let instruction = program[position]
        let name = instruction[0]
        let x = instruction[1]
        let y = instruction.count > 2 ? valueOf(registers, instruction[2]) : 0
        switch name {
        case "snd":
            lastSound = valueOf(registers, x)
        case "rcv":
            if valueOf(registers, x) != 0 { return lastSound }
        case "jgz":
            if valueOf(registers, x) > 0 {
                position += y
                continue
            }
        default:
            arithmetic(&registers, name, x, y)
        }
        position += 1
    }
    return lastSound
}

func runUntilBlocked(_ me: Program, _ other: Program) -> Int {
    var executed = 0
    while me.position >= 0 && me.position < program.count {
        let instruction = program[me.position]
        let name = instruction[0]
        let x = instruction[1]
        let y = instruction.count > 2 ? valueOf(me.registers, instruction[2]) : 0
        switch name {
        case "snd":
            other.queue.append(valueOf(me.registers, x))
            me.sent += 1
        case "rcv":
            if me.queue.isEmpty { return executed }  // wait for the other program
            me.registers[x] = me.queue.removeFirst()
        case "jgz":
            if valueOf(me.registers, x) > 0 {
                me.position += y
                executed += 1
                continue
            }
        default:
            arithmetic(&me.registers, name, x, y)
        }
        me.position += 1
        executed += 1
    }
    return executed
}

let part1Res = recoverFrequency()

// Take turns until neither program can move: that is the deadlock
let program0 = Program(0)
let program1 = Program(1)
while runUntilBlocked(program0, program1) + runUntilBlocked(program1, program0) > 0 {}
let part2Res = program1.sent

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
