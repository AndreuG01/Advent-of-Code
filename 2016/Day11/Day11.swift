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

// A pair is one number: generator floor * 4 + chip floor. Sorted pairs and the
// elevator make the state: elements are interchangeable, which is what makes the
// search small enough
struct State: Hashable {
    var elevator: Int
    var pairs: [Int]
}

func isSafe(_ pairs: [Int]) -> Bool {
    let generatorFloors = Set(pairs.map { $0 / 4 })
    // A chip away from its generator is fried if any other generator is there
    return pairs.allSatisfy { $0 / 4 == $0 % 4 || !generatorFloors.contains($0 % 4) }
}

func minSteps(_ start: [Int], _ numFloors: Int) -> Int {
    let top = numFloors - 1
    let goal = State(elevator: top, pairs: [Int](repeating: top * 4 + top, count: start.count))
    let first = State(elevator: 0, pairs: start.sorted())

    var seen: Set<State> = [first]
    var queue = [(first, 0)]
    var head = 0
    while head < queue.count {
        let (state, steps) = queue[head]
        head += 1
        if state == goal {
            return steps
        }

        // Items on this floor, as (index of the pair, 0 for generator or 1 for chip)
        var items: [(Int, Int)] = []
        for (i, pair) in state.pairs.enumerated() {
            if pair / 4 == state.elevator { items.append((i, 0)) }
            if pair % 4 == state.elevator { items.append((i, 1)) }
        }

        for newFloor in [state.elevator - 1, state.elevator + 1] where newFloor >= 0 && newFloor < numFloors {
            for a in 0..<items.count {
                for b in a..<items.count {  // a == b carries a single item
                    var newPairs = state.pairs
                    for (i, kind) in [items[a], items[b]] {
                        if kind == 0 {
                            newPairs[i] = newFloor * 4 + newPairs[i] % 4
                        } else {
                            newPairs[i] = newPairs[i] / 4 * 4 + newFloor
                        }
                    }
                    newPairs.sort()
                    let newState = State(elevator: newFloor, pairs: newPairs)
                    if isSafe(newPairs) && seen.insert(newState).inserted {
                        queue.append((newState, steps + 1))
                    }
                }
            }
        }
    }
    return -1
}

let fileContent = readLines()
let numFloors = fileContent.count

var generators: [String: Int] = [:]
var microchips: [String: Int] = [:]
for (floor, line) in fileContent.enumerated() {
    let parts = words(line)
    for (i, word) in parts.enumerated() {
        if i > 0 && word.hasPrefix("generator") {
            generators[parts[i - 1]] = floor
        }
        if let range = word.range(of: "-compatible") {
            microchips[String(word[..<range.lowerBound])] = floor
        }
    }
}

var pairs = generators.keys.map { generators[$0]! * 4 + microchips[$0]! }

let part1Res = minSteps(pairs, numFloors)
// Part 2: two more elements, with generator and chip on the first floor
pairs += [0, 0]
let part2Res = minSteps(pairs, numFloors)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
