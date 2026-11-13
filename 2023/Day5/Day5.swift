import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

typealias Mapping = (destination: Int, source: Int, length: Int)
typealias Range2 = (start: Int, end: Int)

func seedLocation(_ original: Int, _ maps: [[Mapping]]) -> Int {
    var seed = original
    for currMap in maps {
        for mapping in currMap where mapping.source <= seed && seed < mapping.source + mapping.length {
            seed += mapping.destination - mapping.source
            break
        }
    }
    return seed
}

// Cut every [start, end) range into the pieces each mapping moves. Whatever no
// mapping touches stays where it is
func mapRanges(_ original: [Range2], _ currMap: [Mapping]) -> [Range2] {
    var ranges = original
    var moved: [Range2] = []
    for mapping in currMap {
        let offset = mapping.destination - mapping.source
        var remaining: [Range2] = []
        for (start, end) in ranges {
            let overlapStart = max(start, mapping.source)
            let overlapEnd = min(end, mapping.source + mapping.length)
            if overlapStart >= overlapEnd {
                remaining.append((start, end))
                continue
            }
            moved.append((overlapStart + offset, overlapEnd + offset))
            if start < overlapStart { remaining.append((start, overlapStart)) }
            if overlapEnd < end { remaining.append((overlapEnd, end)) }
        }
        ranges = remaining
    }
    return moved + ranges
}

let fileContent = readLines()
let seeds = fileContent[0].split(separator: " ").dropFirst().map { Int($0)! }

var maps: [[Mapping]] = []
for line in fileContent[1...] where !line.isEmpty {
    if line.hasSuffix(":") {
        maps.append([])
    } else {
        let nums = line.split(separator: " ").map { Int($0)! }
        maps[maps.count - 1].append((nums[0], nums[1], nums[2]))
    }
}

let part1Res = seeds.map { seedLocation($0, maps) }.min()!

// Part 2: the seeds line is made of (start, length) pairs
var ranges: [Range2] = stride(from: 0, to: seeds.count, by: 2).map { (seeds[$0], seeds[$0] + seeds[$0 + 1]) }
for currMap in maps {
    ranges = mapRanges(ranges, currMap)
}

let part2Res = ranges.map { $0.start }.min()!

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
