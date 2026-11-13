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

let moves: [Character: (Int, Int)] = ["U": (-1, 0), "D": (1, 0), "L": (0, -1), "R": (0, 1)]

let squareKeypad = ["123", "456", "789"]
let diamondKeypad = ["  1  ", " 234 ", "56789", " ABC ", "  D  "]

func isKey(_ keypad: [[Character]], _ row: Int, _ col: Int) -> Bool {
    return row >= 0 && row < keypad.count && col >= 0 && col < keypad[row].count && keypad[row][col] != " "
}

func bathroomCode(_ lines: [String]) -> String {
    let keypad = lines.map { Array($0) }

    // Both keypads start on the 5
    var row = keypad.firstIndex { $0.contains("5") }!
    var col = keypad[row].firstIndex(of: "5")!

    var code = ""
    for line in fileContent {
        for move in line {
            let (dr, dc) = moves[move]!
            if isKey(keypad, row + dr, col + dc) {  // moves off the keypad are ignored
                row += dr
                col += dc
            }
        }
        code.append(keypad[row][col])
    }
    return code
}

print("Part 1 res: \(bathroomCode(squareKeypad))")
print("Part 2 res: \(bathroomCode(diamondKeypad))")
