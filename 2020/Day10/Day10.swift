import Foundation

func readText() -> String {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines)
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func words(_ line: String, _ separator: Character = " ") -> [String] {
    return line.split(separator: separator).map(String.init)
}

var adapters = readLines().map { Int($0)! }.sorted()
adapters = [0] + adapters + [adapters.last! + 3]  // the outlet and the device

let differences = (1..<adapters.count).map { adapters[$0] - adapters[$0 - 1] }
let part1Res = differences.filter { $0 == 1 }.count * differences.filter { $0 == 3 }.count

// Part 2: the ways to reach an adapter are the sum of the ways to reach
// the adapters up to 3 jolts below it
var ways = [0: 1]
for adapter in adapters.dropFirst() {
    ways[adapter] = [1, 2, 3].reduce(0) { $0 + (ways[adapter - $1] ?? 0) }
}
let part2Res = ways[adapters.last!]!

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
