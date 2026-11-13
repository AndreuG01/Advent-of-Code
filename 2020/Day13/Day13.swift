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

let lines = readLines()
let earliest = Int(lines[0])!

// (position in the list, bus ID), ignoring the buses out of service
var buses: [(Int, Int)] = []
for (i, bus) in words(lines[1], ",").enumerated() where bus != "x" {
    buses.append((i, Int(bus)!))
}

var part1Res = 0
var part2Res = 0

var bestWait = -1
for (_, bus) in buses {
    let wait = (bus - earliest % bus) % bus
    if bestWait == -1 || wait < bestWait {
        bestWait = wait
        part1Res = bus * wait
    }
}

// Part 2: once a timestamp works for some buses, it works again every lcm of them
// (the IDs are prime, so their product), so each new bus is found jumping by that step
var step = 1
for (position, bus) in buses {
    while (part2Res + position) % bus != 0 {
        part2Res += step
    }
    step *= bus
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
