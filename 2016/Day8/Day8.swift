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

// The example uses a smaller screen
let isExample = inputPath().contains("example")
let width = isExample ? 7 : 50
let height = isExample ? 3 : 6
var screen = [[Bool]](repeating: [Bool](repeating: false, count: width), count: height)

func rect(_ wide: Int, _ tall: Int) {
    for row in 0..<tall {
        for col in 0..<wide {
            screen[row][col] = true
        }
    }
}

func rotateRow(_ row: Int, _ by: Int) {
    let old = screen[row]
    for col in 0..<width {
        screen[row][col] = old[((col - by) % width + width) % width]
    }
}

func rotateColumn(_ col: Int, _ by: Int) {
    let column = screen.map { $0[col] }
    for row in 0..<height {
        screen[row][col] = column[((row - by) % height + height) % height]
    }
}

for line in fileContent {
    let parts = words(line)
    if parts[0] == "rect" {
        // e.g. "rect 3x2"
        let size = words(parts[1], "x")
        rect(Int(size[0])!, Int(size[1])!)
    } else if parts[1] == "row" {
        // e.g. "rotate row y=0 by 4"
        rotateRow(Int(parts[2].dropFirst(2))!, Int(parts[4])!)
    } else {
        // e.g. "rotate column x=1 by 1"
        rotateColumn(Int(parts[2].dropFirst(2))!, Int(parts[4])!)
    }
}

let part1Res = screen.reduce(0) { $0 + $1.filter { $0 }.count }

// Part 2: the screen shows letters 5 columns wide, the last one usually empty
let font: [String: String] = [
    ".##..#..#.#..#.####.#..#.#..#.": "A",
    "###..#..#.###..#..#.#..#.###..": "B",
    ".##..#..#.#....#....#..#..##..": "C",
    "####.#....###..#....#....####.": "E",
    "####.#....###..#....#....#....": "F",
    ".##..#..#.#....#.##.#..#..###.": "G",
    "#..#.#..#.####.#..#.#..#.#..#.": "H",
    ".###...#....#....#....#...###.": "I",
    "..##....#....#....#.#..#..##..": "J",
    "#..#.#.#..##...#.#..#.#..#..#.": "K",
    "#....#....#....#....#....####.": "L",
    ".##..#..#.#..#.#..#.#..#..##..": "O",
    "###..#..#.#..#.###..#....#....": "P",
    "###..#..#.#..#.###..#.#..#..#.": "R",
    ".###.#....#.....##.....#.###..": "S",
    "#..#.#..#.#..#.#..#.#..#..##..": "U",
    "#...##...#.#.#...#....#....#..": "Y",
    "####....#...#...#...#....####.": "Z",
]

var part2Res = ""
for start in stride(from: 0, to: width - 4, by: 5) {
    var shape = ""
    for row in 0..<height {
        for col in start..<(start + 5) {
            shape += screen[row][col] ? "#" : "."
        }
    }
    part2Res += font[shape] ?? "?"
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
