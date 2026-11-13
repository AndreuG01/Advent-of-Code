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

func words(_ line: String, _ separator: Character = " ") -> [String] {
    return line.split(separator: separator).map(String.init)
}

struct Particle {
    var position: [Int]
    var velocity: [Int]
    let acceleration: [Int]
}

func manhattan(_ vector: [Int]) -> Int {
    return vector.reduce(0) { $0 + abs($1) }
}

// After t ticks a position is p + v * t + a * t * (t + 1) / 2, so jump far ahead
// and compare distances. Comparing |a| alone is not enough: particles can tie.
func distanceAfter(_ particle: Particle, _ ticks: Int) -> Int {
    return manhattan((0..<3).map { i in
        particle.position[i] + particle.velocity[i] * ticks + particle.acceleration[i] * ticks * (ticks + 1) / 2
    })
}

let particles = readLines().map { line -> Particle in
    // e.g. "p=< 3,0,0>, v=< 2,0,0>, a=<-1,0,0>"
    let values = line.split(whereSeparator: { !$0.isNumber && $0 != "-" }).map { Int($0)! }
    return Particle(
        position: Array(values[0..<3]), velocity: Array(values[3..<6]), acceleration: Array(values[6..<9]))
}

var part1Res = 0
for i in 1..<particles.count where distanceAfter(particles[i], 1_000_000) < distanceAfter(particles[part1Res], 1_000_000) {
    part1Res = i
}

// Part 2: tick until collisions are long over
var alive = particles
for _ in 0..<1000 {
    var places: [[Int]: Int] = [:]
    for index in alive.indices {
        for i in 0..<3 {
            alive[index].velocity[i] += alive[index].acceleration[i]
            alive[index].position[i] += alive[index].velocity[i]
        }
        places[alive[index].position, default: 0] += 1
    }
    alive = alive.filter { places[$0.position] == 1 }
}
let part2Res = alive.count

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
