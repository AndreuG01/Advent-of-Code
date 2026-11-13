import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func gcd(_ a: Int, _ b: Int) -> Int {
    return b == 0 ? a : gcd(b, a % b)
}

let fileContent = readLines()
let instructions = Array(fileContent[0])
var positions: [String: [String]] = [:]

for line in fileContent[2...] {
    let chars = Array(line)
    positions[String(chars[0..<3])] = [String(chars[7..<10]), String(chars[12..<15])]
}

func solve(_ startNodes: [String]) -> Int {
    var res = 1
    for node in startNodes {
        var numSteps = 0
        var searchPos = node
        while !searchPos.hasSuffix("Z") {
            let dir = instructions[numSteps % instructions.count]
            searchPos = positions[searchPos]![dir == "L" ? 0 : 1]
            numSteps += 1
        }
        res = res / gcd(res, numSteps) * numSteps
    }
    return res
}

let part2Start = positions.keys.filter { $0.hasSuffix("A") }

// The second example has no AAA node, so part 1 only runs when it exists
let part1Res = positions["AAA"] != nil ? solve(["AAA"]) : 0
let part2Res = solve(part2Start)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
