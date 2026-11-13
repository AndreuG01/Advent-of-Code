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

// Every integer in the text, with its sign
func findNumbers(_ text: String) -> [Int] {
    let chars = Array(text.utf8)
    let minus = UInt8(ascii: "-")
    let isDigit: (UInt8) -> Bool = { $0 >= 48 && $0 <= 57 }
    var numbers: [Int] = []
    var i = 0
    while i < chars.count {
        let negative = chars[i] == minus && i + 1 < chars.count && isDigit(chars[i + 1])
        if negative || isDigit(chars[i]) {
            let start = i
            i += 1
            while i < chars.count && isDigit(chars[i]) { i += 1 }
            numbers.append(Int(String(decoding: chars[start..<i], as: UTF8.self))!)
        } else {
            i += 1
        }
    }
    return numbers
}

struct Beacon: Hashable {
    let x: Int
    let y: Int
    let z: Int

    var axes: [Int] { return [x, y, z] }
}

struct Rotation {
    let order: [Int]  // axis for x, y and z
    let signs: [Int]  // sign for x, y and z
}

func allRotations() -> [Rotation] {
    var rotations: [Rotation] = []
    let orders = [[0, 1, 2], [1, 2, 0], [2, 0, 1], [0, 2, 1], [2, 1, 0], [1, 0, 2]]
    for (i, order) in orders.enumerated() {
        let orderSign = i < 3 ? 1 : -1  // the last 3 orders swap two axes, which mirrors the space
        for signX in [1, -1] {
            for signY in [1, -1] {
                for signZ in [1, -1] where orderSign * signX * signY * signZ == 1 {  // skip the mirrored ones
                    rotations.append(Rotation(order: order, signs: [signX, signY, signZ]))
                }
            }
        }
    }
    return rotations
}

func rotate(_ beacons: [Beacon], _ rotation: Rotation) -> [Beacon] {
    return beacons.map { beacon in
        let axes = beacon.axes
        return Beacon(
            x: axes[rotation.order[0]] * rotation.signs[0],
            y: axes[rotation.order[1]] * rotation.signs[1],
            z: axes[rotation.order[2]] * rotation.signs[2]
        )
    }
}

// If 12 beacons match, returns the position of the second scanner seen from the first one
func findOffset(_ known: [Beacon], _ rotated: [Beacon]) -> Beacon? {
    var offsets: [Beacon: Int] = [:]
    for first in known {
        for second in rotated {
            let offset = Beacon(x: first.x - second.x, y: first.y - second.y, z: first.z - second.z)
            offsets[offset, default: 0] += 1
            if offsets[offset]! >= 12 { return offset }
        }
    }
    return nil
}

var scanners: [[Beacon]] = []
for line in readLines() {
    if line.hasPrefix("---") {
        scanners.append([])
    } else if !line.isEmpty {
        let coordinates = findNumbers(line)
        scanners[scanners.count - 1].append(Beacon(x: coordinates[0], y: coordinates[1], z: coordinates[2]))
    }
}

let rotations = allRotations()

// Put every scanner in the coordinates of scanner 0
var positions = [Beacon(x: 0, y: 0, z: 0)]
var aligned = [scanners[0]]
var pending = Array(scanners.dropFirst())

var current = 0
while current < aligned.count {
    var i = 0
    while i < pending.count {
        var found = false
        for rotation in rotations {
            let rotated = rotate(pending[i], rotation)
            if let offset = findOffset(aligned[current], rotated) {
                aligned.append(rotated.map { Beacon(x: $0.x + offset.x, y: $0.y + offset.y, z: $0.z + offset.z) })
                positions.append(offset)
                found = true
                break
            }
        }
        if found {
            pending.remove(at: i)
        } else {
            i += 1
        }
    }
    current += 1
}

let part1Res = Set(aligned.joined()).count

var part2Res = 0
for first in positions {
    for second in positions {
        part2Res = max(part2Res, abs(first.x - second.x) + abs(first.y - second.y) + abs(first.z - second.z))
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
