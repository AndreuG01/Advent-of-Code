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

func register(_ operand: String) -> Int? {
    return ["a": 0, "b": 1, "c": 2, "d": 3][operand]
}

func value(_ registers: [Int], _ operand: String) -> Int {
    if let index = register(operand) { return registers[index] }
    return Int(operand)!
}

func isAddLoop(_ program: [[String]], _ i: Int) -> Bool {
    // "inc x, dec y, jnz y -2" adds y to x one by one
    if i + 2 >= program.count { return false }
    let first = program[i], second = program[i + 1], third = program[i + 2]
    return first[0] == "inc" && second[0] == "dec" && third[0] == "jnz" && third[1] == second[1] && third[2] == "-2"
}

func isClock(_ program: [[String]], _ a: Int) -> Bool {
    var registers = [a, 0, 0, 0]
    var expected = 0
    var seen: Set<[Int]> = []  // program states right after each output
    var i = 0
    while i < program.count {
        if isAddLoop(program, i) {
            let target = register(program[i][1])!
            let counter = register(program[i + 1][1])!
            registers[target] += registers[counter]
            registers[counter] = 0
            i += 3
            continue
        }

        let instruction = program[i]
        switch instruction[0] {
        case "cpy":
            registers[register(instruction[2])!] = value(registers, instruction[1])
        case "inc":
            registers[register(instruction[1])!] += 1
        case "dec":
            registers[register(instruction[1])!] -= 1
        case "jnz":
            if value(registers, instruction[1]) != 0 {
                i += value(registers, instruction[2])
                continue
            }
        default:  // out
            if value(registers, instruction[1]) != expected {
                return false
            }
            expected = 1 - expected
            // Back in a state already seen: the signal repeats forever
            if !seen.insert([i, expected] + registers).inserted {
                return true
            }
        }
        i += 1
    }
    return false
}

let program = readLines().map { words($0) }

var a = 1
while !isClock(program, a) {
    a += 1
}

print("Part 1 res: \(a)")
print("Part 2 res: Merry Christmas!")
