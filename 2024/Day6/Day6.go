package main

import (
	"fmt"
	"os"
	"strings"
)

func readText(path string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimRight(string(data), " \t\r\n")
}

func readLines(path string) []string {
	return strings.Split(readText(path), "\n")
}

var directions = [4][2]int{{0, -1}, {1, 0}, {0, 1}, {-1, 0}}
var fileContent []string
var boundsX, boundsY, startX, startY int

func getsStuck(extraX, extraY int) bool {
	x, y, dirIdx := startX, startY, 0
	// Remembering the state only when the guard turns is enough to spot a loop
	turns := map[[3]int]bool{}
	for {
		nx, ny := x+directions[dirIdx][0], y+directions[dirIdx][1]
		if nx < 0 || nx > boundsX || ny < 0 || ny > boundsY {
			return false
		}
		if fileContent[ny][nx] == '#' || (nx == extraX && ny == extraY) {
			state := [3]int{x, y, dirIdx}
			if turns[state] {
				return true
			}
			turns[state] = true
			dirIdx = (dirIdx + 1) % 4
		} else {
			x, y = nx, ny
		}
	}
}

func main() {
	fileContent = readLines(os.Args[1])
	boundsY = len(fileContent) - 1
	boundsX = len(fileContent[0]) - 1

	for i, line := range fileContent {
		if found := strings.IndexByte(line, '^'); found >= 0 {
			startY = i
			startX = found
		}
	}

	visited := map[[2]int]bool{{startX, startY}: true}
	x, y, dirIdx := startX, startY, 0
	for {
		nx, ny := x+directions[dirIdx][0], y+directions[dirIdx][1]
		if nx < 0 || nx > boundsX || ny < 0 || ny > boundsY {
			break
		}
		if fileContent[ny][nx] == '#' {
			dirIdx = (dirIdx + 1) % 4
		} else {
			x, y = nx, ny
			visited[[2]int{x, y}] = true
		}
	}
	fmt.Printf("Part 1 res: %d\n", len(visited))

	// Part 2: an extra obstruction only changes the route if the guard would
	// walk into it, so the only candidates are the cells of the original route.
	part2Res := 0
	for cell := range visited {
		if (cell[0] != startX || cell[1] != startY) && getsStuck(cell[0], cell[1]) {
			part2Res++
		}
	}
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
