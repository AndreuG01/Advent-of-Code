import Foundation

func readLines() -> [String] {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

// Swift has no heap in its standard library
struct Heap {
    var items: [(heat: Int, row: Int, col: Int, vertical: Int)] = []

    mutating func push(_ item: (heat: Int, row: Int, col: Int, vertical: Int)) {
        items.append(item)
        var child = items.count - 1
        while child > 0 {
            let parent = (child - 1) / 2
            if items[parent].heat <= items[child].heat { break }
            items.swapAt(parent, child)
            child = parent
        }
    }

    mutating func pop() -> (heat: Int, row: Int, col: Int, vertical: Int)? {
        if items.isEmpty { return nil }
        items.swapAt(0, items.count - 1)
        let top = items.removeLast()
        var parent = 0
        while true {
            let left = parent * 2 + 1
            let right = left + 1
            var smallest = parent
            if left < items.count && items[left].heat < items[smallest].heat { smallest = left }
            if right < items.count && items[right].heat < items[smallest].heat { smallest = right }
            if smallest == parent { break }
            items.swapAt(parent, smallest)
            parent = smallest
        }
        return top
    }
}

let grid = readLines().map { $0.utf8.map { Int($0) - 48 } }
let numRows = grid.count
let numCols = grid[0].count

// Dijkstra. After each move the crucible must turn, so the state only needs
// the position and whether the last move was horizontal or vertical
func leastHeatLoss(_ minStraight: Int, _ maxStraight: Int) -> Int {
    var queue = Heap()
    queue.push((0, 0, 0, 0))
    queue.push((0, 0, 0, 1))
    var best = [Int](repeating: Int.max, count: numRows * numCols * 2)

    while let (heat, row, col, vertical) = queue.pop() {
        if row == numRows - 1 && col == numCols - 1 { return heat }
        let key = (row * numCols + col) * 2 + vertical
        if best[key] <= heat { continue }
        best[key] = heat

        // Turn and go straight for every allowed distance, on both sides
        for sign in [-1, 1] {
            var newHeat = heat
            for steps in 1...maxStraight {
                let newRow = row + (vertical == 1 ? 0 : sign * steps)
                let newCol = col + (vertical == 1 ? sign * steps : 0)
                if newRow < 0 || newRow >= numRows || newCol < 0 || newCol >= numCols { break }
                newHeat += grid[newRow][newCol]
                if steps >= minStraight { queue.push((newHeat, newRow, newCol, 1 - vertical)) }
            }
        }
    }
    return -1
}

print("Part 1 res: \(leastHeatLoss(1, 3))")
print("Part 2 res: \(leastHeatLoss(4, 10))")
