import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

let hash = UInt8(ascii: "#"), dot = UInt8(ascii: ".")

// Dynamic programming: ways[pos][group] = ways to place combinations[group...] in arrangement[pos...]
func countArrangements(_ arrangement: [UInt8], _ combinations: [Int]) -> Int {
    let length = arrangement.count
    let groups = combinations.count
    var ways = [[Int]](repeating: [Int](repeating: 0, count: groups + 1), count: length + 2)
    ways[length][groups] = 1
    ways[length + 1][groups] = 1

    for pos in stride(from: length - 1, through: 0, by: -1) {
        for group in stride(from: groups, through: 0, by: -1) {
            var res = 0
            if arrangement[pos] != hash { res += ways[pos + 1][group] }  // This spring can be operational

            if arrangement[pos] != dot && group < groups {  // A group can start here
                let end = pos + combinations[group]
                let fits = end <= length && !arrangement[pos..<end].contains(dot)
                if fits && (end == length || arrangement[end] != hash) {
                    res += ways[end + 1][group + 1]  // One operational spring after the group
                }
            }
            ways[pos][group] = res
        }
    }
    return ways[0][0]
}

var part1Res = 0
var part2Res = 0

for line in readLines() {
    let parts = line.split(separator: " ").map(String.init)
    let arrangement = parts[0]
    let combinations = parts[1].split(separator: ",").map { Int($0)! }

    part1Res += countArrangements(Array(arrangement.utf8), combinations)

    // Part 2: five copies of the row, joined by ?
    let unfolded = [String](repeating: arrangement, count: 5).joined(separator: "?")
    let unfoldedCombinations = (0..<5).flatMap { _ in combinations }
    part2Res += countArrangements(Array(unfolded.utf8), unfoldedCombinations)
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
