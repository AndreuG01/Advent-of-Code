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

// (row, col) of every button; " " marks the gap the arms must never point at
let numericKeypad: [Character: (Int, Int)] = [
    "7": (0, 0), "8": (0, 1), "9": (0, 2),
    "4": (1, 0), "5": (1, 1), "6": (1, 2),
    "1": (2, 0), "2": (2, 1), "3": (2, 2),
    " ": (3, 0), "0": (3, 1), "A": (3, 2),
]
let directionalKeypad: [Character: (Int, Int)] = [
    " ": (0, 0), "^": (0, 1), "A": (0, 2),
    "<": (1, 0), "v": (1, 1), ">": (1, 2),
]

func candidateMoves(_ keypad: [Character: (Int, Int)], _ start: Character, _ end: Character) -> [String] {
    // Changing direction as few times as possible is always best, so only try
    // all horizontal moves then all vertical ones, or the other way round,
    // skipping whichever order would sweep the arm over the gap
    let (r1, c1) = keypad[start]!
    let (r2, c2) = keypad[end]!
    let horizontal = String(repeating: c2 > c1 ? ">" : "<", count: abs(c2 - c1))
    let vertical = String(repeating: r2 > r1 ? "v" : "^", count: abs(r2 - r1))
    let gap = keypad[" "]!

    var moves: [String] = []
    if (r1, c2) != gap { moves.append(horizontal + vertical + "A") }
    if (r2, c1) != gap { moves.append(vertical + horizontal + "A") }
    return moves
}

var cache: [String: Int] = [:]

// Fewest presses on my own keypad needed for the robot `robots` levels away to
// type `sequence`. Every arm starts on A and goes back to A after each press it
// makes, so each move can be solved independently.
func presses(_ sequence: String, _ robots: Int, _ numeric: Bool = false) -> Int {
    if robots == 0 { return sequence.count }
    let key = "\(sequence),\(robots),\(numeric)"
    if let total = cache[key] { return total }

    let keypad = numeric ? numericKeypad : directionalKeypad
    var total = 0
    var start: Character = "A"
    for end in sequence {
        total += candidateMoves(keypad, start, end).map { presses($0, robots - 1) }.min()!
        start = end
    }
    cache[key] = total
    return total
}

func totalComplexity(_ codes: [String], _ robots: Int) -> Int {
    var total = 0
    for code in codes {
        total += presses(code, robots, true) * Int(code.dropLast())!
    }
    return total
}

let codes = readLines()

// The robot at the door plus the two robots on directional keypads
print("Part 1 res: \(totalComplexity(codes, 3))")
// Part 2: the robot at the door plus 25 robots on directional keypads
print("Part 2 res: \(totalComplexity(codes, 26))")
