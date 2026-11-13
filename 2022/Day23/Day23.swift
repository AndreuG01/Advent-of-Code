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

struct Elf: Hashable {
    let row: Int
    let column: Int

    func moved(_ offset: (Int, Int)) -> Elf {
        return Elf(row: row + offset.0, column: column + offset.1)
    }
}

// N, S, W, E, each with the three positions it needs free
let DIRECTIONS = [
    [(-1, -1), (-1, 0), (-1, 1)],
    [(1, -1), (1, 0), (1, 1)],
    [(-1, -1), (0, -1), (1, -1)],
    [(-1, 1), (0, 1), (1, 1)],
]

var elves: Set<Elf> = []

// Plays one round. Returns if any elf moved.
func playRound(_ round: Int) -> Bool {
    var proposals: [Elf: [Elf]] = [:]
    for elf in elves {
        if !DIRECTIONS.joined().contains(where: { elves.contains(elf.moved($0)) }) { continue }

        for k in 0..<4 {
            let direction = DIRECTIONS[(round + k) % 4]
            if !direction.contains(where: { elves.contains(elf.moved($0)) }) {
                proposals[elf.moved(direction[1]), default: []].append(elf)
                break
            }
        }
    }

    var moved = false
    for (target, candidates) in proposals where candidates.count == 1 {
        elves.remove(candidates[0])
        elves.insert(target)
        moved = true
    }
    return moved
}

for (row, line) in readLines().enumerated() {
    for (column, char) in line.enumerated() where char == "#" {
        elves.insert(Elf(row: row, column: column))
    }
}

var part1Res = 0
var round = 0
while playRound(round) {
    round += 1
    if round == 10 {
        let rows = elves.map { $0.row }
        let columns = elves.map { $0.column }
        part1Res = (rows.max()! - rows.min()! + 1) * (columns.max()! - columns.min()! + 1) - elves.count
    }
}
let part2Res = round + 1

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
