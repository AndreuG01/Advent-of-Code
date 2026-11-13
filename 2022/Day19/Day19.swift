import Foundation

func inputPath() -> String {
    return CommandLine.arguments[1]
}

func readRaw() -> String {
    return try! String(contentsOfFile: inputPath(), encoding: .utf8)
}

func readText() -> String {
    return readRaw().trimmingCharacters(in: .whitespacesAndNewlines)
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func words(_ line: String, _ separator: Character = " ") -> [String] {
    return line.split(separator: separator).map(String.init)
}

// Every number in the text, with its sign
func numbers(_ text: String) -> [Int] {
    var nums: [Int] = []
    var current = ""
    for char in text + " " {
        if char.isNumber || (char == "-" && current.isEmpty) {
            current.append(char)
        } else {
            if let num = Int(current) { nums.append(num) }
            current = ""
        }
    }
    return nums
}

struct Blueprint {
    let id: Int
    let oreOre: Int
    let clayOre: Int
    let obsidianOre: Int
    let obsidianClay: Int
    let geodeOre: Int
    let geodeObsidian: Int
}

func ceilDiv(_ a: Int, _ b: Int) -> Int {
    return a <= 0 ? 0 : (a + b - 1) / b
}

// Instead of going minute by minute, decide which robot to build next and jump to when it is ready.
// A geode robot is counted as all the geodes it will open, so geodes need no other state.
func search(_ b: Blueprint, _ time: Int, _ ore: Int, _ clay: Int, _ obsidian: Int, _ oreRobots: Int, _ clayRobots: Int, _ obsidianRobots: Int, _ geodes: Int, _ best: inout Int) {
    best = max(best, geodes)
    // Even building a geode robot every minute from now on would not be enough
    if geodes + time * (time - 1) / 2 <= best { return }

    if obsidianRobots > 0 {
        let wait = max(ceilDiv(b.geodeOre - ore, oreRobots), ceilDiv(b.geodeObsidian - obsidian, obsidianRobots)) + 1
        if wait < time {
            search(b, time - wait, ore + oreRobots * wait - b.geodeOre, clay + clayRobots * wait,
                   obsidian + obsidianRobots * wait - b.geodeObsidian, oreRobots, clayRobots, obsidianRobots, geodes + time - wait, &best)
        }
    }
    if clayRobots > 0 && obsidianRobots < b.geodeObsidian {
        let wait = max(ceilDiv(b.obsidianOre - ore, oreRobots), ceilDiv(b.obsidianClay - clay, clayRobots)) + 1
        if wait < time {
            search(b, time - wait, ore + oreRobots * wait - b.obsidianOre, clay + clayRobots * wait - b.obsidianClay,
                   obsidian + obsidianRobots * wait, oreRobots, clayRobots, obsidianRobots + 1, geodes, &best)
        }
    }
    // No need for more robots of a type than what can be spent in a minute
    if clayRobots < b.obsidianClay {
        let wait = ceilDiv(b.clayOre - ore, oreRobots) + 1
        if wait < time {
            search(b, time - wait, ore + oreRobots * wait - b.clayOre, clay + clayRobots * wait,
                   obsidian + obsidianRobots * wait, oreRobots, clayRobots + 1, obsidianRobots, geodes, &best)
        }
    }
    if oreRobots < max(b.oreOre, b.clayOre, b.obsidianOre, b.geodeOre) {
        let wait = ceilDiv(b.oreOre - ore, oreRobots) + 1
        if wait < time {
            search(b, time - wait, ore + oreRobots * wait - b.oreOre, clay + clayRobots * wait,
                   obsidian + obsidianRobots * wait, oreRobots + 1, clayRobots, obsidianRobots, geodes, &best)
        }
    }
}

func mostGeodes(_ blueprint: Blueprint, _ time: Int) -> Int {
    var best = 0
    search(blueprint, time, 0, 0, 0, 1, 0, 0, 0, &best)
    return best
}

// Every blueprint has 7 numbers, whatever the line breaks are
let nums = numbers(readText())
var blueprints: [Blueprint] = []
for i in stride(from: 0, to: nums.count, by: 7) {
    blueprints.append(Blueprint(id: nums[i], oreOre: nums[i + 1], clayOre: nums[i + 2], obsidianOre: nums[i + 3],
                                obsidianClay: nums[i + 4], geodeOre: nums[i + 5], geodeObsidian: nums[i + 6]))
}

let part1Res = blueprints.reduce(0) { $0 + $1.id * mostGeodes($1, 24) }
let part2Res = blueprints.prefix(3).reduce(1) { $0 * mostGeodes($1, 32) }

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
