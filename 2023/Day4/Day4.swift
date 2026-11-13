import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func numbers(_ text: Substring) -> [Int] {
    return text.split(separator: " ").map { Int($0)! }
}

let lines = readLines()

var part1Res = 0
var copies = [Int](repeating: 1, count: lines.count)  // copies[i] = how many instances of card i we have

for (i, line) in lines.enumerated() {
    let nums = line.split(separator: ":")[1].split(separator: "|")
    let winNums = numbers(nums[0])
    let myNums = numbers(nums[1])

    let points = myNums.filter { winNums.contains($0) }.count
    if points > 0 { part1Res += 1 << (points - 1) }

    // Every instance of this card wins one copy of each of the next cards
    for j in (i + 1)..<max(i + 1, min(i + 1 + points, lines.count)) {
        copies[j] += copies[i]
    }
}

let part2Res = copies.reduce(0, +)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
