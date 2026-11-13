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

let FONT: [String: Character] = [
    ".##.#..##..######..##..#": "A", "###.#..####.#..##..####.": "B", ".##.#..##...#...#..#.##.": "C",
    "#####...###.#...#...####": "E", "#####...###.#...#...#...": "F", ".##.#..##...#.###..#.###": "G",
    "#..##..######..##..##..#": "H", ".###..#...#...#...#..###": "I", "..##...#...#...##..#.##.": "J",
    "#..##.#.##..#.#.#.#.#..#": "K", "#...#...#...#...#...####": "L", ".##.#..##..##..##..#.##.": "O",
    "###.#..##..####.#...#...": "P", "###.#..##..####.#.#.#..#": "R", ".####...#....##....####.": "S",
    "#..##..##..##..##..#.##.": "U", "#...#....#.#..#...#...#.": "Y", "####...#..#..#..#...####": "Z",
]

func readLetters(_ image: [[Character]]) -> String {
    // Letters are 4 wide and 6 tall, with 1 empty column between them
    var letters = ""
    for start in stride(from: 0, to: image[0].count, by: 5) {
        var shape = ""
        for row in image {
            for column in start..<(start + 4) {
                shape.append(column < row.count ? row[column] : ".")
            }
        }
        if shape.contains("#") {
            letters.append(FONT[shape] ?? "?")
        }
    }
    return letters
}

let digits = Array(readText())

// The example image is 2x2, the real one 25x6
let width = digits.count >= 150 ? 25 : 2
let height = digits.count >= 150 ? 6 : 2
let size = width * height
let layers = stride(from: 0, to: digits.count, by: size).map { Array(digits[$0..<($0 + size)]) }

func count(_ layer: [Character], _ digit: Character) -> Int {
    return layer.filter { $0 == digit }.count
}

var fewestZeros = layers[0]
for layer in layers where count(layer, "0") < count(fewestZeros, "0") {
    fewestZeros = layer
}
let part1Res = count(fewestZeros, "1") * count(fewestZeros, "2")

// The first layer that isn't transparent (2) gives the colour of each pixel
var pixels: [Character] = []
for i in 0..<size {
    let colour = layers.first { $0[i] != "2" }![i]
    pixels.append(colour == "1" ? "#" : ".")
}
let image = stride(from: 0, to: size, by: width).map { Array(pixels[$0..<($0 + width)]) }
let part2Res = height == 6 ? readLetters(image) : "0"

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
