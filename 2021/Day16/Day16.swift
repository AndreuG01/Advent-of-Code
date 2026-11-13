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

let GROUP_LENGTH = 5

var bits: [Int] = []
for char in readText() {
    let value = char.hexDigitValue!
    for bit in [3, 2, 1, 0] {
        bits.append((value >> bit) & 1)
    }
}
var position = 0
var versionSum = 0

func readBits(_ amount: Int) -> Int {
    var value = 0
    for _ in 0..<amount {
        value = value * 2 + bits[position]
        position += 1
    }
    return value
}

func readLiteral() -> Int {
    var value = 0
    var lastGroup = false
    while !lastGroup {
        lastGroup = readBits(1) == 0
        value = value * 16 + readBits(GROUP_LENGTH - 1)
    }
    return value
}

func applyOperation(_ id: Int, _ values: [Int]) -> Int {
    switch id {
    case 0: return values.reduce(0, +)
    case 1: return values.reduce(1, *)
    case 2: return values.min()!
    case 3: return values.max()!
    case 5: return values[0] > values[1] ? 1 : 0
    case 6: return values[0] < values[1] ? 1 : 0
    default: return values[0] == values[1] ? 1 : 0
    }
}

// Reads the packet at position, adding its version to versionSum, and returns its value
func readPacket() -> Int {
    versionSum += readBits(3)
    let id = readBits(3)
    if id == 4 { return readLiteral() }

    var values: [Int] = []
    if readBits(1) == 0 {
        let lengthSubpackets = readBits(15)
        let end = position + lengthSubpackets
        while position < end {
            values.append(readPacket())
        }
    } else {
        for _ in 0..<readBits(11) {
            values.append(readPacket())
        }
    }
    return applyOperation(id, values)
}

let part2Res = readPacket()
let part1Res = versionSum

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
