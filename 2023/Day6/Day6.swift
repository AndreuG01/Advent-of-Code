import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func computeCombinations(_ time: Int, _ distance: Int) -> Int {
    var combinations = 0
    for j in 0...time where j * (time - j) > distance {
        combinations += 1
    }
    return combinations
}

let fileContent = readLines()
let times = fileContent[0].split(separator: " ").dropFirst().map(String.init)
let distances = fileContent[1].split(separator: " ").dropFirst().map(String.init)

var part1Res = 1
for i in 0..<times.count {
    part1Res *= computeCombinations(Int(times[i])!, Int(distances[i])!)
}

let part2Res = computeCombinations(Int(times.joined())!, Int(distances.joined())!)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
