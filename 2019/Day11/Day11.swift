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

func parseProgram(_ text: String) -> [Int] {
    return text.split(separator: ",").map { Int($0)! }
}

final class Intcode {
    var memory: [Int]
    var ip = 0
    var base = 0
    var inputs: [Int] = []
    var nextInput = 0
    var outputs: [Int] = []
    var halted = false

    init(_ program: [Int]) {
        memory = program
    }

    var hasInput: Bool {
        return nextInput < inputs.count
    }

    func get(_ address: Int) -> Int {
        return address < memory.count ? memory[address] : 0
    }

    func set(_ address: Int, _ value: Int) {
        if address >= memory.count {
            memory.append(contentsOf: [Int](repeating: 0, count: address + 1 - memory.count))
        }
        memory[address] = value
    }

    func address(_ offset: Int) -> Int {
        // The digits above the opcode give the mode of each parameter
        let powers = [1, 10, 100, 1000, 10000]
        let mode = get(ip) / powers[offset + 1] % 10
        if mode == 0 { return get(ip + offset) }
        if mode == 1 { return ip + offset }
        return base + get(ip + offset)
    }

    func run() {
        // Runs until the program halts, or until it needs an input it doesn't have
        while true {
            let opcode = get(ip) % 100
            if opcode == 99 {
                halted = true
                return
            }
            if opcode == 3 && !hasInput { return }
            switch opcode {
            case 1, 2, 7, 8:
                let a = get(address(1))
                let b = get(address(2))
                var value: Int
                if opcode == 1 {
                    value = a + b
                } else if opcode == 2 {
                    value = a * b
                } else if opcode == 7 {
                    value = a < b ? 1 : 0
                } else {
                    value = a == b ? 1 : 0
                }
                set(address(3), value)
                ip += 4
            case 3:
                set(address(1), inputs[nextInput])
                nextInput += 1
                ip += 2
            case 4:
                outputs.append(get(address(1)))
                ip += 2
            case 5, 6:
                let condition = get(address(1)) != 0
                if condition == (opcode == 5) {
                    ip = get(address(2))
                } else {
                    ip += 3
                }
            default:
                base += get(address(1))
                ip += 2
            }
        }
    }
}

let FONT: [String: Character] = [
    ".##.#..##..######..##..#": "A", "###.#..####.#..##..####.": "B", ".##.#..##...#...#..#.##.": "C",
    "#####...###.#...#...####": "E", "#####...###.#...#...#...": "F", ".##.#..##...#.###..#.###": "G",
    "#..##..######..##..##..#": "H", ".###..#...#...#...#..###": "I", "..##...#...#...##..#.##.": "J",
    "#..##.#.##..#.#.#.#.#..#": "K", "#...#...#...#...#...####": "L", ".##.#..##..##..##..#.##.": "O",
    "###.#..##..####.#...#...": "P", "###.#..##..####.#.#.#..#": "R", ".####...#....##....####.": "S",
    "#..##..##..##..##..#.##.": "U", "#...#....#.#..#...#...#.": "Y", "####...#..#..#..#...####": "Z",
]

func readLetters(_ image: [[Character]]) -> String {
    // Letters are 4 wide and 6 tall, with 1 empty column between them
    var letters = ""
    for start in stride(from: 0, to: image[0].count, by: 5) {
        var shape = ""
        for row in image {
            for column in start..<(start + 4) {
                shape.append(column < row.count ? row[column] : ".")
            }
        }
        if shape.contains("#") {
            letters.append(FONT[shape] ?? "?")
        }
    }
    return letters
}

struct Point: Hashable {
    let x: Int
    let y: Int
}

let program = parseProgram(readText())

func paint(_ startColour: Int) -> [Point: Int] {
    let robot = Intcode(program)
    var panels = [Point(x: 0, y: 0): startColour]
    var x = 0, y = 0
    var dx = 0, dy = -1
    while !robot.halted {
        robot.inputs.append(panels[Point(x: x, y: y)] ?? 0)
        robot.run()
        let colour = robot.outputs[robot.outputs.count - 2]
        let turn = robot.outputs[robot.outputs.count - 1]
        panels[Point(x: x, y: y)] = colour
        // y grows downwards
        (dx, dy) = turn == 1 ? (-dy, dx) : (dy, -dx)
        x += dx
        y += dy
    }
    return panels
}

let part1Res = paint(0).count

let panels = paint(1)
let white = panels.filter { $0.value == 1 }.keys
let minX = white.map { $0.x }.min()!
let minY = white.map { $0.y }.min()!
let maxX = white.map { $0.x }.max()!
var image: [[Character]] = []
for y in minY..<(minY + 6) {
    image.append((minX...maxX).map { panels[Point(x: $0, y: y)] == 1 ? "#" : "." })
}
let part2Res = readLetters(image)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
