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

// Swift has no deque: an array that only moves its start is enough here
struct Queue {
    var items: [Int]
    var head = 0

    var count: Int { return items.count - head }

    mutating func popFirst() -> Int {
        head += 1
        return items[head - 1]
    }

    mutating func append(_ item: Int) {
        items.append(item)
    }
}

func stealFromNext(_ numElves: Int) -> Int {
    var elves = Queue(items: Array(1...numElves))
    while elves.count > 1 {
        elves.append(elves.popFirst())  // the current elf goes to the back
        _ = elves.popFirst()  // and the next one leaves
    }
    return elves.popFirst()
}

func stealFromAcross(_ numElves: Int) -> Int {
    // Two halves: the current elf is the front of left, the one across is the
    // front of right. Removing from the middle would be far too slow
    var left = Queue(items: Array(1...(numElves / 2)))
    var right = Queue(items: Array((numElves / 2 + 1)...numElves))
    while left.count > 0 {
        _ = right.popFirst()
        right.append(left.popFirst())
        // The current elf moved to the other side: balance the halves again
        if right.count > left.count + 1 {
            left.append(right.popFirst())
        }
    }
    return right.popFirst()
}

let numElves = Int(readText())!

print("Part 1 res: \(stealFromNext(numElves))")
print("Part 2 res: \(stealFromAcross(numElves))")
