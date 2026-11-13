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

func operate(_ name: String, _ r: [Int], _ a: Int, _ b: Int) -> Int {
    switch name {
    case "addr": return r[a] + r[b]
    case "addi": return r[a] + b
    case "mulr": return r[a] * r[b]
    case "muli": return r[a] * b
    case "banr": return r[a] & r[b]
    case "bani": return r[a] & b
    case "borr": return r[a] | r[b]
    case "bori": return r[a] | b
    case "setr": return r[a]
    case "seti": return a
    case "gtir": return a > r[b] ? 1 : 0
    case "gtri": return r[a] > b ? 1 : 0
    case "gtrr": return r[a] > r[b] ? 1 : 0
    case "eqir": return a == r[b] ? 1 : 0
    case "eqri": return r[a] == b ? 1 : 0
    default: return r[a] == r[b] ? 1 : 0  // eqrr
    }
}

let names = ["addr", "addi", "mulr", "muli", "banr", "bani", "borr", "bori", "setr", "seti", "gtir", "gtri", "gtrr", "eqir", "eqri", "eqrr"]

func run(_ name: String, _ registers: [Int], _ a: Int, _ b: Int, _ c: Int) -> [Int] {
    var result = registers
    result[c] = operate(name, registers, a, b)
    return result
}

let fileContent = readText()

// The samples and the test program are separated by a few empty lines
let parts = fileContent.components(separatedBy: "\n\n\n\n")
let samples = parts[0].components(separatedBy: "\n\n")

// possible[opcode] = the operations that fit every sample seen with that opcode
var part1Res = 0
var possible: [Int: Set<String>] = [:]
for sample in samples {
    let numbers = numbersIn(sample)
    let before = Array(numbers[0..<4])
    let after = Array(numbers[8..<12])
    let (opcode, a, b, c) = (numbers[4], numbers[5], numbers[6], numbers[7])

    let matching = Set(names.filter { run($0, before, a, b, c) == after })
    if matching.count >= 3 { part1Res += 1 }
    possible[opcode] = (possible[opcode] ?? Set(names)).intersection(matching)
}

// An opcode with a single option takes that option away from the others
var opcodes: [Int: String] = [:]
while let (opcode, options) = possible.first(where: { $0.value.count == 1 }) {
    let name = options.first!
    possible[opcode] = nil
    opcodes[opcode] = name
    for key in possible.keys { possible[key]!.remove(name) }
}

var registers = [0, 0, 0, 0]
if parts.count > 1 {
    for line in parts[1].split(separator: "\n") {
        let numbers = numbersIn(String(line))
        registers = run(opcodes[numbers[0]]!, registers, numbers[1], numbers[2], numbers[3])
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(registers[0])")
