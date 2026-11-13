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

func fuelFor(_ mass: Int) -> Int {
    return mass / 3 - 2
}

func totalFuel(_ mass: Int) -> Int {
    // The fuel also has mass, so keep adding fuel until it needs none
    var total = 0
    var fuel = fuelFor(mass)
    while fuel > 0 {
        total += fuel
        fuel = fuelFor(fuel)
    }
    return total
}

var part1Res = 0
var part2Res = 0
for line in readLines() {
    part1Res += fuelFor(Int(line)!)
    part2Res += totalFuel(Int(line)!)
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
