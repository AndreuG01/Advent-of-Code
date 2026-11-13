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

class Directory {
    let parent: Directory?
    var dirs: [String: Directory] = [:]  // Names repeat in different places of the tree, so only look among the children
    var files: [Int] = []

    init(parent: Directory?) {
        self.parent = parent
    }

    func sizeFilesDir(_ allSizes: inout [Int]) -> Int {
        var res = files.reduce(0, +)
        for child in dirs.values {
            res += child.sizeFilesDir(&allSizes)
        }
        allSizes.append(res)
        return res
    }
}

let fileContent = readLines()

let root = Directory(parent: nil)
var currDir = root

for line in fileContent {
    let parts = words(line)
    if parts[0] == "$" {
        if parts[1] == "cd" {
            if parts[2] == "/" {
                currDir = root
            } else if parts[2] == ".." {
                currDir = currDir.parent!
            } else {
                currDir = currDir.dirs[parts[2]]!
            }
        }
    } else if parts[0] == "dir" {
        currDir.dirs[parts[1]] = Directory(parent: currDir)
    } else {
        currDir.files.append(Int(parts[0])!)
    }
}

var allSizes: [Int] = []
let used = root.sizeFilesDir(&allSizes)

let part1Res = allSizes.filter { $0 <= 100000 }.reduce(0, +)

// The disk has 70000000, and the update needs 30000000 free
let toFree = 30000000 - (70000000 - used)
let part2Res = allSizes.filter { $0 >= toFree }.min()!

print("Part 1 res: \(part1Res)")
print("Part 2 res: \(part2Res)")
