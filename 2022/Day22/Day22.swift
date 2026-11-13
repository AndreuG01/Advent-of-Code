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

struct Vec: Equatable {
    var x: Int
    var y: Int
    var z: Int

    static prefix func - (a: Vec) -> Vec { return Vec(x: -a.x, y: -a.y, z: -a.z) }
    static func + (a: Vec, b: Vec) -> Vec { return Vec(x: a.x + b.x, y: a.y + b.y, z: a.z + b.z) }
    static func * (a: Vec, k: Int) -> Vec { return Vec(x: a.x * k, y: a.y * k, z: a.z * k) }
    func dot(_ b: Vec) -> Int { return x * b.x + y * b.y + z * b.z }
}

// A face of the cube, with its place in the map and how it sits in 3D:
// right and down are the map directions, and normal points out of the cube
struct Face {
    var row: Int
    var column: Int
    var right: Vec
    var down: Vec
    var normal: Vec
}

let DI = [0, 1, 0, -1]
let DJ = [1, 0, -1, 0]
let SPACE = UInt8(ascii: " ")
let WALL = UInt8(ascii: "#")

var board: [[UInt8]] = []

func tile(_ i: Int, _ j: Int) -> UInt8 {
    if i < 0 || i >= board.count || j < 0 || j >= board[0].count { return SPACE }
    return board[i][j]
}

func turned(_ facing: Int, _ turn: Character) -> Int {
    if turn == "R" { return (facing + 1) % 4 }
    if turn == "L" { return (facing + 3) % 4 }
    return facing
}

func password(_ i: Int, _ j: Int, _ facing: Int) -> Int {
    return 1000 * (i + 1) + 4 * (j + 1) + facing
}

func walkFlat(_ steps: [(number: Int, turn: Character)]) -> Int {
    let rows = board.count
    let columns = board[0].count
    var i = 0
    var j = board[0].firstIndex(of: UInt8(ascii: "."))!
    var facing = 0
    for step in steps {
        for _ in 0..<step.number {
            var nextI = i
            var nextJ = j
            // Keep going around the map until coming back to a tile
            repeat {
                nextI = (nextI + DI[facing] + rows) % rows
                nextJ = (nextJ + DJ[facing] + columns) % columns
            } while tile(nextI, nextJ) == SPACE
            if tile(nextI, nextJ) == WALL { break }
            i = nextI
            j = nextJ
        }
        facing = turned(facing, step.turn)
    }
    return password(i, j, facing)
}

// Folds the map: walking over an edge of a face turns right, down and normal around that edge
func foldCube(_ size: Int) -> [Face] {
    let firstColumn = board[0].firstIndex { $0 != SPACE }! / size
    var faces = [Face(row: 0, column: firstColumn, right: Vec(x: 1, y: 0, z: 0), down: Vec(x: 0, y: 1, z: 0), normal: Vec(x: 0, y: 0, z: 1))]
    var seen: Set<[Int]> = [[0, firstColumn]]
    var current = 0
    while current < faces.count {
        let face = faces[current]
        for direction in 0..<4 {
            let row = face.row + DI[direction]
            let column = face.column + DJ[direction]
            if tile(row * size, column * size) == SPACE || seen.contains([row, column]) { continue }
            var next = face
            next.row = row
            next.column = column
            if direction == 0 {
                next.normal = face.right
                next.right = -face.normal
            } else if direction == 1 {
                next.normal = face.down
                next.down = -face.normal
            } else if direction == 2 {
                next.normal = -face.right
                next.right = face.normal
            } else {
                next.normal = -face.down
                next.down = face.normal
            }
            faces.append(next)
            seen.insert([row, column])
        }
        current += 1
    }
    return faces
}

func walkCube(_ steps: [(number: Int, turn: Character)]) -> Int {
    let tiles = board.joined().filter { $0 != SPACE }.count
    let size = Int(Double(tiles / 6).squareRoot())
    let faces = foldCube(size)

    var i = 0
    var j = board[0].firstIndex(of: UInt8(ascii: "."))!
    var facing = 0
    for step in steps {
        for _ in 0..<step.number {
            var nextI = i + DI[facing]
            var nextJ = j + DJ[facing]
            var nextFacing = facing
            let sameFace = nextI >= 0 && nextJ >= 0 && nextI / size == i / size && nextJ / size == j / size
            if !sameFace {
                let face = faces.first { $0.row == i / size && $0.column == j / size }!
                let heading = [face.right, face.down, -face.right, -face.down][facing]
                // Over the edge, the new face looks where we were heading and we now go against the old normal
                let other = faces.first { $0.normal == heading }!
                let newHeading = -face.normal

                // Tiles use doubled coordinates from the centre of the face, so that they are always integers
                let position = face.right * (2 * (j % size) + 1 - size) + face.down * (2 * (i % size) + 1 - size)
                let alongEdge = position + heading * (-position.dot(heading))
                let arrival = alongEdge + newHeading * (1 - size)
                nextI = other.row * size + (arrival.dot(other.down) + size - 1) / 2
                nextJ = other.column * size + (arrival.dot(other.right) + size - 1) / 2
                nextFacing = [other.right, other.down, -other.right, -other.down].firstIndex(of: newHeading)!
            }
            if tile(nextI, nextJ) == WALL { break }
            i = nextI
            j = nextJ
            facing = nextFacing
        }
        facing = turned(facing, step.turn)
    }
    return password(i, j, facing)
}

let sections = readRaw().components(separatedBy: "\n\n")
let boardLines = sections[0].split(separator: "\n").map { Array($0.utf8) }
let width = boardLines.map { $0.count }.max()!
board = boardLines.map { $0 + [UInt8](repeating: SPACE, count: width - $0.count) }

// How much to walk, and where to turn afterwards
var steps: [(number: Int, turn: Character)] = []
var number = 0
for char in sections[1].trimmingCharacters(in: .whitespacesAndNewlines) {
    if let digit = char.wholeNumberValue {
        number = number * 10 + digit
    } else {
        steps.append((number, char))
        number = 0
    }
}
steps.append((number, " "))

let part1Res = walkFlat(steps)
let part2Res = walkCube(steps)

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
