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

let fileContent = readLines()

func registerOf(_ line: String) -> Int {
    return Int(words(line, ":")[1].dropFirst())!
}

let registerA = registerOf(fileContent[0])
let registerB = registerOf(fileContent[1])
let registerC = registerOf(fileContent[2])
let program = words(String(words(fileContent[4], ":")[1].dropFirst()), ",").map { Int($0)! }

func run(_ startA: Int, _ startB: Int, _ startC: Int) -> [Int] {
    var a = startA
    var b = startB
    var c = startC

    func combo(_ operand: Int) -> Int {
        switch operand {
        case 4: return a
        case 5: return b
        case 6: return c
        default: return operand
        }
    }
    func divide(_ operand: Int) -> Int {
        let shift = combo(operand)
        return shift >= 63 ? 0 : a >> shift
    }

    var instructionCounter = 0
    var outputs: [Int] = []
    while instructionCounter < program.count {
        let opcode = program[instructionCounter]
        let operand = program[instructionCounter + 1]
        switch opcode {
        case 0: a = divide(operand)
        case 1: b ^= operand
        case 2: b = combo(operand) % 8
        case 3:
            if a != 0 {
                instructionCounter = operand
                continue
            }
        case 4: b ^= c
        case 5: outputs.append(combo(operand) % 8)
        case 6: b = divide(operand)
        default: c = divide(operand)
        }
        instructionCounter += 2
    }
    return outputs
}

let part1Res = run(registerA, registerB, registerC).map(String.init).joined(separator: ",")
print("Part 1 res: \(part1Res)")

// Part 2: the program is a loop that outputs one value and then divides A by
// 8 (adv 3) until A is 0. So the last output only depends on the highest 3
// bits of A, the one before it on the next 3 bits, and so on. Build A from
// the end of the program backwards, 3 bits at a time, keeping every value
// whose output matches the tail of the program seen so far.
var candidates = [0]
for i in stride(from: program.count - 1, through: 0, by: -1) {
    let tail = Array(program[i...])
    var nextCandidates: [Int] = []
    for candidate in candidates {
        for bits in 0..<8 where run(candidate * 8 + bits, registerB, registerC) == tail {
            nextCandidates.append(candidate * 8 + bits)
        }
    }
    candidates = nextCandidates
}

if let part2Res = candidates.filter({ $0 > 0 }).min() {
    print("Part 2 res: \(part2Res)")
} else {
    print("Part 2: no value of A makes this program output itself")
}
