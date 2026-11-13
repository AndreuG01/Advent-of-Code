import Foundation

func inputPath() -> String {
    return CommandLine.arguments[1]
}

func readText() -> String {
    let text = try! String(contentsOfFile: inputPath(), encoding: .utf8)
    var end = text.endIndex
    while end > text.startIndex && text[text.index(before: end)].isWhitespace {
        end = text.index(before: end)
    }
    return String(text[..<end])
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

// Every integer in a line, with its sign when it has one
func numbersIn(_ line: String) -> [Int] {
    let chars = Array(line.utf8)
    var numbers: [Int] = []
    var i = 0
    func isDigit(_ c: UInt8) -> Bool { return c >= 48 && c <= 57 }
    while i < chars.count {
        let negative = chars[i] == 45 && i + 1 < chars.count && isDigit(chars[i + 1])
        if isDigit(chars[i]) || negative {
            var end = i + (negative ? 1 : 0)
            var value = 0
            while end < chars.count && isDigit(chars[end]) {
                value = value * 10 + Int(chars[end]) - 48
                end += 1
            }
            numbers.append(negative ? -value : value)
            i = end
        } else {
            i += 1
        }
    }
    return numbers
}

// readText only trims the end: the spaces at the start are part of the map
let grid = readLines().map { Array($0) }

class Cart {
    var x, y, dx, dy: Int
    var turns = 0
    var crashed = false

    init(_ x: Int, _ y: Int, _ dx: Int, _ dy: Int) {
        self.x = x
        self.y = y
        self.dx = dx
        self.dy = dy
    }

    func move() {
        x += dx
        y += dy
        let track = grid[y][x]
        if track == "/" {
            (dx, dy) = (-dy, -dx)
        } else if track == "\\" {
            (dx, dy) = (dy, dx)
        } else if track == "+" {
            // Left, straight, right, and again
            if turns % 3 == 0 {
                (dx, dy) = (dy, -dx)
            } else if turns % 3 == 2 {
                (dx, dy) = (-dy, dx)
            }
            turns += 1
        }
    }
}

let directions: [Character: (Int, Int)] = ["^": (0, -1), ">": (1, 0), "v": (0, 1), "<": (-1, 0)]

var carts: [Cart] = []
for (y, row) in grid.enumerated() {
    for (x, cell) in row.enumerated() {
        if let (dx, dy) = directions[cell] { carts.append(Cart(x, y, dx, dy)) }
    }
}

var firstCrash = ""
while carts.count > 1 {
    // Carts move in reading order
    carts.sort { ($0.y, $0.x) < ($1.y, $1.x) }
    for cart in carts where !cart.crashed {
        cart.move()
        for other in carts where other !== cart && !other.crashed && other.x == cart.x && other.y == cart.y {
            cart.crashed = true
            other.crashed = true
            if firstCrash.isEmpty { firstCrash = "\(cart.x),\(cart.y)" }
        }
    }
    carts = carts.filter { !$0.crashed }
}

print("Part 1 res: \(firstCrash)")
print("Part 2 res: \(carts[0].x),\(carts[0].y)")
