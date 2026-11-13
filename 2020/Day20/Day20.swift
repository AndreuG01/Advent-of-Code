import Foundation

func readText() -> String {
    let text = try! String(contentsOfFile: CommandLine.arguments[1], encoding: .utf8)
    return text.trimmingCharacters(in: .whitespacesAndNewlines)
}

func readLines() -> [String] {
    return readText().split(separator: "\n", omittingEmptySubsequences: false).map(String.init)
}

func words(_ line: String, _ separator: Character = " ") -> [String] {
    return line.split(separator: separator).map(String.init)
}

typealias Tile = [[Character]]

var tiles: [Int: Tile] = [:]
for block in readText().components(separatedBy: "\n\n") {
    let lines = words(block, "\n")
    let tileId = Int(lines[0].dropFirst(5).dropLast())!  // e.g. "Tile 2311:"
    tiles[tileId] = lines.dropFirst().map { Array($0) }
}

// Top, right, bottom and left
func borders(_ tile: Tile) -> [String] {
    return [
        String(tile[0]),
        String(tile.map { $0.last! }),
        String(tile.last!),
        String(tile.map { $0[0] }),
    ]
}

// A flipped tile has its border reversed, so both ways count as the same border
func canonical(_ border: String) -> String {
    return min(border, String(border.reversed()))
}

// The IDs of the tiles that have each border
var tilesWith: [String: [Int]] = [:]
for (tileId, tile) in tiles {
    for border in borders(tile) {
        tilesWith[canonical(border), default: []].append(tileId)
    }
}

func isOuter(_ border: String) -> Bool {
    return tilesWith[canonical(border)]!.count == 1
}

// The corners are the tiles with two borders that match nothing
var part1Res = 1
var corners: [Int] = []
for (tileId, tile) in tiles where borders(tile).filter({ isOuter($0) }).count == 2 {
    corners.append(tileId)
    part1Res *= tileId
}

func rotate(_ tile: Tile) -> Tile {
    return (0..<tile[0].count).map { col in tile.reversed().map { $0[col] } }
}

// The four rotations of the tile, and the same flipped
func orientations(_ start: Tile) -> [Tile] {
    var res: [Tile] = []
    var tile = start
    for _ in 0..<4 {
        tile = rotate(tile)
        res.append(tile)
        res.append(tile.map { $0.reversed() })
    }
    return res
}

// The other tile with that border, turned so its side (0 top, 3 left) is that border
func neighbour(_ tileId: Int, _ border: String, _ side: Int) -> (Int, Tile) {
    let other = tilesWith[canonical(border)]!.first { $0 != tileId }!
    let tile = orientations(tiles[other]!).first { borders($0)[side] == border }!
    return (other, tile)
}

// Part 2: start at a corner turned to be the top left one, and go on from there
let size = Int(Double(tiles.count).squareRoot().rounded())
var firstId = corners[0]
var firstTile = orientations(tiles[firstId]!).first { isOuter(borders($0)[0]) && isOuter(borders($0)[3]) }!

var image: Tile = []
for tileRow in 0..<size {
    var rowTiles = [(firstId, firstTile)]
    for _ in 0..<(size - 1) {
        let (tileId, tile) = rowTiles.last!
        rowTiles.append(neighbour(tileId, borders(tile)[1], 3))
    }
    if tileRow < size - 1 {
        (firstId, firstTile) = neighbour(firstId, borders(firstTile)[2], 0)
    }

    // Without the borders of the tiles
    for line in 1..<(firstTile.count - 1) {
        image.append(rowTiles.flatMap { $0.1[line].dropFirst().dropLast() })
    }
}

let monster = [
    "                  # ",
    "#    ##    ##    ###",
    " #  #  #  #  #  #   ",
].map { Array($0) }
var monsterCells: [(Int, Int)] = []
for (r, line) in monster.enumerated() {
    for (c, char) in line.enumerated() where char == "#" {
        monsterCells.append((r, c))
    }
}

// Only one orientation of the image has monsters
var part2Res = 0
for picture in orientations(image) {
    var found = Set<Int>()
    for row in 0...(picture.count - monster.count) {
        for col in 0...(picture[0].count - monster[0].count) {
            if monsterCells.allSatisfy({ picture[row + $0.0][col + $0.1] == "#" }) {
                for (r, c) in monsterCells {
                    found.insert((row + r) * picture[0].count + col + c)
                }
            }
        }
    }
    if !found.isEmpty {
        let total = picture.reduce(0) { $0 + $1.filter { $0 == "#" }.count }
        part2Res = total - found.count
    }
}

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
