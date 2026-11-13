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

struct Sensor {
    let x: Int
    let y: Int
    let beaconX: Int
    let beaconY: Int
    let radius: Int
}

func covered(_ sensors: [Sensor], _ x: Int, _ y: Int) -> Bool {
    return sensors.contains { abs($0.x - x) + abs($0.y - y) <= $0.radius }
}

let sensors = readLines().map { line -> Sensor in
    let nums = numbers(line)
    return Sensor(x: nums[0], y: nums[1], beaconX: nums[2], beaconY: nums[3], radius: abs(nums[0] - nums[2]) + abs(nums[1] - nums[3]))
}

let isExample = inputPath().contains("example")
let targetY = isExample ? 10 : 2000000
let limit = isExample ? 20 : 4000000

// Part 1: join the ranges each sensor covers in the row
var ranges: [(from: Int, to: Int)] = []
for sensor in sensors {
    let reach = sensor.radius - abs(sensor.y - targetY)
    if reach >= 0 { ranges.append((sensor.x - reach, sensor.x + reach)) }
}
ranges.sort { $0.from < $1.from }

var part1Res = 0
var coveredTo = Int.min + 1
for range in ranges {
    let from = max(range.from, coveredTo + 1)
    if from <= range.to {
        part1Res += range.to - from + 1
        coveredTo = range.to
    }
}
part1Res -= Set(sensors.filter { $0.beaconY == targetY }.map { $0.beaconX }).count

// Part 2: there is only one free spot, so it touches the outside edge of several sensors.
// Those edges are diagonals, y = x + a or y = -x + b, so try where they cross.
var rising: [Int] = []
var falling: [Int] = []
for sensor in sensors {
    let edge = sensor.radius + 1
    rising += [sensor.y - sensor.x + edge, sensor.y - sensor.x - edge]
    falling += [sensor.y + sensor.x + edge, sensor.y + sensor.x - edge]
}

var part2Res = 0
for a in rising {
    for b in falling {
        if (b - a) % 2 != 0 { continue }
        let x = (b - a) / 2
        let y = (a + b) / 2
        if x >= 0 && x <= limit && y >= 0 && y <= limit && !covered(sensors, x, y) {
            part2Res = x * 4000000 + y
        }
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
