import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

var part1Res = 0
var part2Res = 0

for line in readLines() {
    let nums = line.split(separator: " ").map { Int($0)! }
    var sequences = [nums]
    while !sequences.last!.allSatisfy({ $0 == 0 }) {
        let last = sequences.last!
        sequences.append((1..<last.count).map { last[$0] - last[$0 - 1] })
    }

    // Extrapolating forwards and backwards, from the bottom row to the top one
    var forwards = 0
    var backwards = 0
    for sequence in sequences.dropLast().reversed() {
        forwards = sequence.last! + forwards
        backwards = sequence[0] - backwards
    }
    part1Res += forwards
    part2Res += backwards
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
