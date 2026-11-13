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

// Dijkstra: always continue from the cheapest point reached so far
func lowestRisk(_ riskMatrix: [[Int]]) -> Int {
    let numRows = riskMatrix.count
    let numColumns = riskMatrix[0].count
    var bestRisk = [[Int]](repeating: [Int](repeating: Int.max, count: numColumns), count: numRows)
    bestRisk[0][0] = 0

    var queue = Heap<(Int, Int)>()
    queue.push(0, (0, 0))
    while let (risk, point) = queue.pop() {
        let (row, column) = point
        if row == numRows - 1 && column == numColumns - 1 { return risk }
        if risk > bestRisk[row][column] { continue }
        for (i, j) in [(row + 1, column), (row - 1, column), (row, column + 1), (row, column - 1)] {
            if i < 0 || i >= numRows || j < 0 || j >= numColumns { continue }
            let newRisk = risk + riskMatrix[i][j]
            if newRisk < bestRisk[i][j] {
                bestRisk[i][j] = newRisk
                queue.push(newRisk, (i, j))
            }
        }
    }
    fatalError("No path")
}

let riskMatrix = readLines().map { $0.map { $0.wholeNumberValue! } }
let numRows = riskMatrix.count
let numColumns = riskMatrix[0].count

// The real cave is the map repeated 5 times in each direction, with risks going up by one each time
var fullMatrix = [[Int]](repeating: [Int](repeating: 0, count: numColumns * 5), count: numRows * 5)
for i in 0..<(numRows * 5) {
    for j in 0..<(numColumns * 5) {
        let risk = riskMatrix[i % numRows][j % numColumns] + i / numRows + j / numColumns
        fullMatrix[i][j] = (risk - 1) % 9 + 1  // 9 wraps back to 1
    }
}

let part1Res = lowestRisk(riskMatrix)
let part2Res = lowestRisk(fullMatrix)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
