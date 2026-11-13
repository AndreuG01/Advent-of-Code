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

struct Point: Hashable {
    let x: Int
    let y: Int
}

func gcd(_ a: Int, _ b: Int) -> Int {
    return b == 0 ? abs(a) : gcd(b, a % b)
}

var asteroids: [Point] = []
for (y, line) in readLines().enumerated() {
    for (x, char) in line.enumerated() where char == "#" {
        asteroids.append(Point(x: x, y: y))
    }
}

func byDirection(_ station: Point) -> [Point: [Point]] {
    // Asteroids in the same direction hide each other: only the closest is visible
    var directions: [Point: [Point]] = [:]
    for asteroid in asteroids where asteroid != station {
        let dx = asteroid.x - station.x
        let dy = asteroid.y - station.y
        let divisor = gcd(dx, dy)
        directions[Point(x: dx / divisor, y: dy / divisor), default: []].append(asteroid)
    }
    return directions
}

func clockwiseAngle(_ direction: Point) -> Double {
    // 0 is straight up, and y grows downwards
    let angle = atan2(Double(direction.x), Double(-direction.y))
    return angle >= 0 ? angle : angle + 2 * Double.pi
}

var station = asteroids[0]
var part1Res = 0
for asteroid in asteroids {
    let visible = byDirection(asteroid).count
    if visible > part1Res {
        part1Res = visible
        station = asteroid
    }
}

func distance(_ asteroid: Point) -> Int {
    return abs(asteroid.x - station.x) + abs(asteroid.y - station.y)
}

// The n-th asteroid in a direction is vaporized on the n-th turn of the laser
var vaporized: [(turn: Int, angle: Double, asteroid: Point)] = []
for (direction, group) in byDirection(station) {
    for (turn, asteroid) in group.sorted(by: { distance($0) < distance($1) }).enumerated() {
        vaporized.append((turn, clockwiseAngle(direction), asteroid))
    }
}
vaporized.sort { ($0.turn, $0.angle) < ($1.turn, $1.angle) }

var part2Res = 0
if vaporized.count >= 200 {
    part2Res = vaporized[199].asteroid.x * 100 + vaporized[199].asteroid.y
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
