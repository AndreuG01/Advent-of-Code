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

// Swift has no priority queue in its standard library, so here is a small binary heap
struct Heap<Element> {
    var items: [(priority: Int, element: Element)] = []

    mutating func push(_ priority: Int, _ element: Element) {
        items.append((priority, element))
        var i = items.count - 1
        while i > 0 && items[i].priority < items[(i - 1) / 2].priority {
            items.swapAt(i, (i - 1) / 2)
            i = (i - 1) / 2
        }
    }

    mutating func pop() -> (priority: Int, element: Element)? {
        if items.isEmpty { return nil }
        items.swapAt(0, items.count - 1)
        let top = items.removeLast()
        var i = 0
        while true {
            var smallest = i
            for child in [2 * i + 1, 2 * i + 2] where child < items.count && items[child].priority < items[smallest].priority {
                smallest = child
            }
            if smallest == i { break }
            items.swapAt(i, smallest)
            i = smallest
        }
        return top
    }
}

let HALLWAY = 11
let ROOM_COLUMNS = [2, 4, 6, 8]
let STEP_ENERGY = [1, 10, 100, 1000]
let EMPTY = UInt8(ascii: ".")
let FIRST_LETTER = UInt8(ascii: "A")

func hallwayClear(_ burrow: [UInt8], _ start: Int, _ end: Int) -> Bool {
    // start itself is not checked, as the amphipod moving can be there
    let step = start < end ? 1 : -1
    var i = start + step
    while i != end + step {
        if burrow[i] != EMPTY { return false }
        i += step
    }
    return true
}

func swapped(_ burrow: [UInt8], _ first: Int, _ second: Int) -> [UInt8] {
    var chars = burrow
    chars.swapAt(first, second)
    return chars
}

// The burrow is the 11 hallway positions and then each room from top to bottom
func nextMoves(_ burrow: [UInt8], _ energy: Int, _ depth: Int) -> [(Int, [UInt8])] {
    var moves: [(Int, [UInt8])] = []

    // From the hallway into its room, only if the room has no strangers
    for position in 0..<HALLWAY {
        let amphipod = burrow[position]
        if amphipod == EMPTY { continue }
        let room = Int(amphipod - FIRST_LETTER)
        let roomStart = HALLWAY + room * depth
        let roomContent = Array(burrow[roomStart..<(roomStart + depth)])
        if roomContent.contains(where: { $0 != EMPTY && $0 != amphipod }) { continue }
        if !hallwayClear(burrow, position, ROOM_COLUMNS[room]) { continue }
        let spot = roomContent.lastIndex(of: EMPTY)!
        let steps = abs(position - ROOM_COLUMNS[room]) + spot + 1
        moves.append((energy + steps * STEP_ENERGY[room], swapped(burrow, position, roomStart + spot)))
    }

    // From the top of a room to the hallway, unless everybody there is already home
    for room in 0..<4 {
        let roomStart = HALLWAY + room * depth
        let roomContent = Array(burrow[roomStart..<(roomStart + depth)])
        let home = FIRST_LETTER + UInt8(room)
        if roomContent.allSatisfy({ $0 == EMPTY || $0 == home }) { continue }
        let top = roomContent.firstIndex { $0 != EMPTY }!
        let amphipod = roomContent[top]
        for position in 0..<HALLWAY {
            if ROOM_COLUMNS.contains(position) || burrow[ROOM_COLUMNS[room]] != EMPTY { continue }
            if !hallwayClear(burrow, ROOM_COLUMNS[room], position) { continue }
            let steps = abs(position - ROOM_COLUMNS[room]) + top + 1
            moves.append((energy + steps * STEP_ENERGY[Int(amphipod - FIRST_LETTER)], swapped(burrow, roomStart + top, position)))
        }
    }
    return moves
}

// Dijkstra: always continue from the burrow that has spent the least energy so far
func leastEnergy(_ rows: [String]) -> Int {
    let depth = rows.count
    let bytes = rows.map { Array($0.utf8) }
    var start = [UInt8](repeating: EMPTY, count: HALLWAY)
    var goal = start
    for room in 0..<4 {
        for row in bytes {
            start.append(row[3 + 2 * room])
            goal.append(FIRST_LETTER + UInt8(room))
        }
    }

    var bestEnergy: [[UInt8]: Int] = [start: 0]
    var queue = Heap<[UInt8]>()
    queue.push(0, start)
    while let (energy, burrow) = queue.pop() {
        if burrow == goal { return energy }
        if energy > bestEnergy[burrow]! { continue }
        for (nextEnergy, nextBurrow) in nextMoves(burrow, energy, depth) {
            if nextEnergy < bestEnergy[nextBurrow] ?? Int.max {
                bestEnergy[nextBurrow] = nextEnergy
                queue.push(nextEnergy, nextBurrow)
            }
        }
    }
    fatalError("No solution")
}

let rows = readLines().filter { line in line.filter { "ABCD".contains($0) }.count == 4 }

let part1Res = leastEnergy(rows)
// The two folded lines of the diagram go between the two rows of the input
let part2Res = leastEnergy([rows[0], "  #D#C#B#A#", "  #D#B#A#C#", rows[1]])

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
