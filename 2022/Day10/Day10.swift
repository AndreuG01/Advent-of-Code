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

// The screen shows letters 4 wide and 6 tall, with 1 empty column between them
let font = [
    ".##.#..##..######..##..#": "A", "###.#..####.#..##..####.": "B",
    ".##.#..##...#...#..#.##.": "C", "#####...###.#...#...####": "E",
    "#####...###.#...#...#...": "F", ".##.#..##...#.###..#.###": "G",
    "#..##..######..##..##..#": "H", "..##...#...#...##..#.##.": "J",
    "#..##.#.##..#.#.#.#.#..#": "K", "#...#...#...#...#...####": "L",
    ".##.#..##..##..##..#.##.": "O", "###.#..##..####.#...#...": "P",
    "###.#..##..####.#.#.#..#": "R", ".####...#....##....####.": "S",
    "#..##..##..##..##..#.##.": "U", "####...#..#..#..#...####": "Z",
]

var screen = [[Character]](repeating: [Character](repeating: ".", count: 40), count: 6)

func readLetters() -> String {
    var letters = ""
    for start in stride(from: 0, to: 40, by: 5) {
        let shape = screen.map { String($0[start..<(start + 4)]) }.joined()
        letters += font[shape] ?? "?"
    }
    return letters
}

let fileContent = readLines()

var cycles = 0
var targetCycles = 20
var numRegister = 1
var part1Res = 0

func tick() {
    cycles += 1
    let row = (cycles - 1) / 40 % 6
    let column = (cycles - 1) % 40
    if abs(column - numRegister) <= 1 { screen[row][column] = "#" }
    if cycles == targetCycles {
        part1Res += cycles * numRegister
        targetCycles += 40
    }
}

for line in fileContent {
    if line.hasPrefix("addx") {
        tick()
        tick()
        numRegister += Int(words(line)[1])!
    } else {
        tick()
    }
}

let part2Res = readLetters()

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
