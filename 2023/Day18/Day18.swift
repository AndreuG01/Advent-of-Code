import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

let directions: [Character: (Int, Int)] = ["R": (0, 1), "D": (1, 0), "L": (0, -1), "U": (-1, 0)]

// Shoelace formula for the area inside the path, and Pick's theorem to add the
// outer half of the trench
func lagoonSize(_ plan: [(Character, Int)]) -> Int {
    var row = 0, col = 0, area = 0, perimeter = 0
    for (direction, meters) in plan {
        let newRow = row + directions[direction]!.0 * meters
        let newCol = col + directions[direction]!.1 * meters
        area += row * newCol - newRow * col
        perimeter += meters
        row = newRow
        col = newCol
    }
    return abs(area) / 2 + perimeter / 2 + 1
}

var plan: [(Character, Int)] = []
var hexPlan: [(Character, Int)] = []
for line in readLines() {
    let words = line.split(separator: " ").map(String.init)
    plan.append((Character(words[0]), Int(words[1])!))

    // Part 2: (#70c710) means 0x70c71 meters in direction 0
    let color = Array(words[2])
    let direction = Array("RDLU")[Int(String(color[7]))!]
    hexPlan.append((direction, Int(String(color[2..<7]), radix: 16)!))
}

print("Part 1 res: \(lagoonSize(plan))")
print("Part 2 res: \(lagoonSize(hexPlan))")
