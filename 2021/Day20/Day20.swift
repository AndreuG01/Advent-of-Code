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

func countLit(_ image: [[Bool]]) -> Int {
    return image.joined().filter { $0 }.count
}

let fileContent = readLines()

// The algorithm can be split over several lines, up to the first empty line
let separator = fileContent.firstIndex(of: "")!
let algorithm = Array(fileContent[..<separator].joined()).map { $0 == "#" }
var image = fileContent[(separator + 1)...].map { $0.map { $0 == "#" } }

// The infinite outside is all the same pixel, but it can change on every step
var outside = false
var part1Res = 0

for step in 0..<50 {
    let rows = image.count
    let columns = image[0].count
    var enhanced = [[Bool]](repeating: [Bool](repeating: false, count: columns + 2), count: rows + 2)
    for i in 0..<(rows + 2) {
        for j in 0..<(columns + 2) {
            var index = 0
            for row in (i - 2)...i {
                for column in (j - 2)...j {
                    let inside = row >= 0 && row < rows && column >= 0 && column < columns
                    let pixel = inside ? image[row][column] : outside
                    index = index * 2 + (pixel ? 1 : 0)
                }
            }
            enhanced[i][j] = algorithm[index]
        }
    }
    outside = algorithm[outside ? 511 : 0]
    image = enhanced
    if step == 1 { part1Res = countLit(image) }
}

let part2Res = countLit(image)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
