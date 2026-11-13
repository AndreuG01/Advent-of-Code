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

// Every integer in the text, with its sign
func findNumbers(_ text: String) -> [Int] {
    let chars = Array(text.utf8)
    let minus = UInt8(ascii: "-")
    let isDigit: (UInt8) -> Bool = { $0 >= 48 && $0 <= 57 }
    var numbers: [Int] = []
    var i = 0
    while i < chars.count {
        let negative = chars[i] == minus && i + 1 < chars.count && isDigit(chars[i + 1])
        if negative || isDigit(chars[i]) {
            let start = i
            i += 1
            while i < chars.count && isDigit(chars[i]) { i += 1 }
            numbers.append(Int(String(decoding: chars[start..<i], as: UTF8.self))!)
        } else {
            i += 1
        }
    }
    return numbers
}

let FONT: [String: String] = [
    ".##.#..##..######..##..#": "A", "###.#..####.#..##..####.": "B", ".##.#..##...#...#..#.##.": "C",
    "#####...###.#...#...####": "E", "#####...###.#...#...#...": "F", ".##.#..##...#.###..#.###": "G",
    "#..##..######..##..##..#": "H", "..##...#...#...##..#.##.": "J", "#..##.#.##..#.#.#.#.#..#": "K",
    "#...#...#...#...#...####": "L", ".##.#..##..##..##..#.##.": "O", "###.#..##..####.#...#...": "P",
    "###.#..##..####.#.#.#..#": "R", ".####...#....##....####.": "S", "#..##..##..##..##..#.##.": "U",
    "####...#..#..#..#...####": "Z",
]

func foldMatrix(_ matrix: inout [[Int]], _ axis: String, _ foldCoordinate: Int) {
    let biggestRow = matrix.count
    let biggestColumn = matrix[0].count
    if axis == "y" {
        // Horizontal fold
        var correspondingRow = foldCoordinate - 1
        for row in (foldCoordinate + 1)..<biggestRow {
            for column in 0..<biggestColumn where matrix[row][column] == 1 {
                matrix[correspondingRow][column] = 1
            }
            correspondingRow -= 1
        }
        for row in foldCoordinate..<biggestRow {
            matrix[row] = [Int](repeating: 0, count: biggestColumn)
        }
    } else {
        // Vertical fold
        for row in 0..<biggestRow {
            var correspondingColumn = foldCoordinate - 1
            for column in (foldCoordinate + 1)..<biggestColumn {
                if matrix[row][column] == 1 { matrix[row][correspondingColumn] = 1 }
                correspondingColumn -= 1
            }
            for column in foldCoordinate..<biggestColumn {
                matrix[row][column] = 0
            }
        }
    }
}

// The folded paper shows letters 4 wide and 6 tall, with 1 empty column between them
func readLetters(_ matrix: [[Int]]) -> String {
    var letters = ""
    for start in stride(from: 0, through: matrix[0].count - 4, by: 5) {
        var shape = ""
        for row in 0..<6 {
            for column in start..<(start + 4) {
                shape += matrix[row][column] == 1 ? "#" : "."
            }
        }
        if shape.contains("#") { letters += FONT[shape] ?? "?" }
    }
    return letters
}

let fileContent = readLines()

// A white line separates the coordinates and the fold instructions
let separator = fileContent.firstIndex(of: "")!
let allPoints = fileContent[..<separator].map { findNumbers($0) }

let biggestColumn = allPoints.map { $0[0] }.max()!
let biggestRow = allPoints.map { $0[1] }.max()!

var matrix = [[Int]](repeating: [Int](repeating: 0, count: biggestColumn + 1), count: biggestRow + 1)
for point in allPoints {
    matrix[point[1]][point[0]] = 1
}

var part1Res = 0
for (i, line) in fileContent[(separator + 1)...].enumerated() {
    let fold = words(words(line).last!, "=")
    foldMatrix(&matrix, fold[0], Int(fold[1])!)
    if i == 0 { part1Res = matrix.joined().reduce(0, +) }
}

let part2Res = readLetters(matrix)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
