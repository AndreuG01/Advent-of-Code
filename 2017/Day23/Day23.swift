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

let program = readLines().map { words($0) }

func valueOf(_ registers: [String: Int], _ operand: String) -> Int {
    return Int(operand) ?? registers[operand] ?? 0
}

func run(_ a: Int, _ stop: Int) -> ([String: Int], Int) {
    var registers = ["a": a]
    var position = 0
    var mulCount = 0
    while position >= 0 && position < program.count && position != stop {
        let instruction = program[position]
        let x = instruction[1]
        let y = valueOf(registers, instruction[2])
        switch instruction[0] {
        case "set":
            registers[x] = y
        case "sub":
            registers[x] = (registers[x] ?? 0) - y
        case "mul":
            registers[x] = (registers[x] ?? 0) * y
            mulCount += 1
        default:
            if valueOf(registers, x) != 0 {
                position += y
                continue
            }
        }
        position += 1
    }
    return (registers, mulCount)
}

func isPrime(_ number: Int) -> Bool {
    var divisor = 2
    while divisor * divisor <= number {
        if number % divisor == 0 { return false }
        divisor += 1
    }
    return true
}

let part1Res = run(0, -1).1
var part2Res = 0

// Part 2: the first 8 instructions set b and c. The rest is two slow nested loops
// that set f to 0 when b is not prime, then add 1 to h and move b forward until it
// reaches c. So h ends as the count of non primes from b to c, in jumps of the
// value in the instruction before the last ("sub b -17").
let registers = run(1, 8).0
let jump = -Int(program[program.count - 2][2])!
for number in stride(from: registers["b"]!, through: registers["c"]!, by: jump) where !isPrime(number) {
    part2Res += 1
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
