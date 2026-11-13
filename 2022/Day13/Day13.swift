import Foundation

func inputPath() -> String {
    return CommandLine.arguments[1]
}

func readRaw() -> String {
    return try! String(contentsOfFile: inputPath(), encoding: .utf8)
}

func readText() -> String {
    return readRaw().trimmingCharacters(in: .whitespacesAndNewlines)
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func words(_ line: String, _ separator: Character = " ") -> [String] {
    return line.split(separator: separator).map(String.init)
}

indirect enum Packet {
    case number(Int)
    case list([Packet])
}

func parse(_ s: [UInt8], _ i: inout Int) -> Packet {
    if s[i] == UInt8(ascii: "[") {
        var items: [Packet] = []
        i += 1
        while s[i] != UInt8(ascii: "]") {
            if s[i] == UInt8(ascii: ",") {
                i += 1
            } else {
                items.append(parse(s, &i))
            }
        }
        i += 1
        return .list(items)
    }
    var number = 0
    while s[i] >= 48 && s[i] <= 57 {
        number = number * 10 + Int(s[i]) - 48
        i += 1
    }
    return .number(number)
}

func parseLine(_ line: String) -> Packet {
    var i = 0
    return parse(Array(line.utf8), &i)
}

// Negative if a goes first, positive if b goes first, 0 if they are the same
func compare(_ a: Packet, _ b: Packet) -> Int {
    switch (a, b) {
    case let (.number(x), .number(y)):
        return x - y
    case (.number, .list):
        return compare(.list([a]), b)
    case (.list, .number):
        return compare(a, .list([b]))
    case let (.list(x), .list(y)):
        for (itemA, itemB) in zip(x, y) {
            let res = compare(itemA, itemB)
            if res != 0 { return res }
        }
        return x.count - y.count
    }
}

let packets = readLines().filter { !$0.isEmpty }.map { parseLine($0) }

var part1Res = 0
for i in stride(from: 0, to: packets.count - 1, by: 2) {
    if compare(packets[i], packets[i + 1]) < 0 { part1Res += i / 2 + 1 }
}

// No need to sort: a divider's position is how many packets go before it
let divider1 = parseLine("[[2]]")
let divider2 = parseLine("[[6]]")
let position1 = 1 + packets.filter { compare($0, divider1) < 0 }.count
let position2 = 2 + packets.filter { compare($0, divider2) < 0 }.count
let part2Res = position1 * position2

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
