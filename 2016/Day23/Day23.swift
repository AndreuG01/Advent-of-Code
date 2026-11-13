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

func isMultiplyLoop(_ program: [[String]], _ i: Int) -> Bool {
    // "cpy b c, inc a, dec c, jnz c -2, dec d, jnz d -5" adds b to a, d times
    if i + 5 >= program.count { return false }
    let block = Array(program[i..<(i + 6)])
    if block.map({ $0[0] }) != ["cpy", "inc", "dec", "jnz", "dec", "jnz"] { return false }
    return block[0][2] == block[2][1] && block[2][1] == block[3][1] && block[3][2] == "-2"
        && block[4][1] == block[5][1] && block[5][2] == "-5"
}

func toggle(_ instruction: [String]) -> [String] {
    if instruction.count == 2 {
        return [instruction[0] == "inc" ? "dec" : "inc", instruction[1]]
    }
    return [instruction[0] == "jnz" ? "cpy" : "jnz", instruction[1], instruction[2]]
}

func run(_ a: Int) -> Int {
    var program = readLines().map { words($0) }  // tgl changes it
    var registers = [a, 0, 0, 0]
    var i = 0
    while i < program.count {
        if isMultiplyLoop(program, i) {
            let target = register(program[i + 1][1])!
            let inner = register(program[i][2])!
            let outer = register(program[i + 4][1])!
            registers[target] += value(registers, program[i][1]) * registers[outer]
            registers[inner] = 0
            registers[outer] = 0
            i += 6
            continue
        }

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
            if let target = register(instruction[2]) {  // a toggled instruction can be invalid
                registers[target] = value(registers, instruction[1])
            }
        case "inc":
            registers[register(instruction[1])!] += 1
        case "dec":
            registers[register(instruction[1])!] -= 1
        case "jnz":
            if value(registers, instruction[1]) != 0 {
                i += value(registers, instruction[2])
                continue
            }
        default:  // tgl
            let target = i + value(registers, instruction[1])
            if target >= 0 && target < program.count {
                program[target] = toggle(program[target])
            }
        }
        i += 1
    }
    return registers[0]
}

print("Part 1 res: \(run(7))")
print("Part 2 res: \(run(12))")
