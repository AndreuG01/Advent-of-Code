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

enum Move {
    case spin(Int)
    case exchange(Int, Int)
    case partner(Character, Character)
}

func dance(_ moves: [Move], _ start: [Character]) -> [Character] {
    var programs = start
    for move in moves {
        switch move {
        case .spin(let size):
            programs = Array(programs.suffix(size) + programs.dropLast(size))
        case .exchange(let a, let b):
            programs.swapAt(a, b)
        case .partner(let a, let b):
            programs.swapAt(programs.firstIndex(of: a)!, programs.firstIndex(of: b)!)
        }
    }
    return programs
}

let moves = words(readText(), ",").map { text -> Move in
    let rest = String(text.dropFirst())
    let parts = words(rest, "/")
    switch text.first! {
    case "s": return .spin(Int(rest)!)
    case "x": return .exchange(Int(parts[0])!, Int(parts[1])!)
    default: return .partner(parts[0].first!, parts[1].first!)
    }
}

// The example dances with five programs instead of sixteen
let size = inputPath().contains("example") ? 5 : 16
let start = (0..<size).map { Character(UnicodeScalar(UInt8(97 + $0))) }

let part1Res = String(dance(moves, start))

// The dance repeats after a few rounds, so a billion dances need only the remainder
var orders: [[Character]] = []
var programs = start
while !orders.contains(programs) {
    orders.append(programs)
    programs = dance(moves, programs)
}
let part2Res = String(orders[1_000_000_000 % orders.count])

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
