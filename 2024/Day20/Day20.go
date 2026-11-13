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

var distanceTo [][]int // -1 for walls
var track [][2]int     // In the order of the race

func abs(value int) int {
	if value < 0 {
		return -value
	}
	return value
}

// How many cheats of at most maxCheat moves save at least 100 picoseconds
func cheatSavings(maxCheat int) int {
	rows, cols := len(distanceTo), len(distanceTo[0])
	res := 0
	// A cheat goes in a straight line through walls from one track tile to
	// another one at most maxCheat moves away (Manhattan distance). It saves
	// the part of the track it skips minus the moves the cheat itself takes.
	for _, tile := range track {
		x, y := tile[0], tile[1]
		for dx := -maxCheat; dx <= maxCheat; dx++ {
			rest := maxCheat - abs(dx)
			for dy := -rest; dy <= rest; dy++ {
				tx, ty := x+dx, y+dy
				if tx < 0 || tx >= rows || ty < 0 || ty >= cols || distanceTo[tx][ty] < 0 {
					continue
				}
				if distanceTo[tx][ty]-distanceTo[x][y]-abs(dx)-abs(dy) >= 100 {
					res++
				}
			}
		}
	}
	return res
}

func main() {
	fileContent := readLines(os.Args[1])

	rows, cols := len(fileContent), len(fileContent[0])
	x, y, endX, endY := 0, 0, 0, 0
	for i := 0; i < rows; i++ {
		for j := 0; j < cols; j++ {
			if fileContent[i][j] == 'S' {
				x, y = i, j
			} else if fileContent[i][j] == 'E' {
				endX, endY = i, j
			}
		}
	}

	// There is a single path from S to E, so walk it and store how many
	// picoseconds it takes to reach every tile of the track
	distanceTo = make([][]int, rows)
	for i := range distanceTo {
		distanceTo[i] = make([]int, cols)
		for j := range distanceTo[i] {
			distanceTo[i][j] = -1
		}
	}
	distanceTo[x][y] = 0
	track = append(track, [2]int{x, y})
	for x != endX || y != endY {
		for _, offset := range [][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}} {
			nx, ny := x+offset[0], y+offset[1]
			if fileContent[nx][ny] != '#' && distanceTo[nx][ny] < 0 {
				distanceTo[nx][ny] = len(track)
				track = append(track, [2]int{nx, ny})
				x, y = nx, ny
				break
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", cheatSavings(2))
	// Part 2: cheats can now last up to 20 picoseconds
	fmt.Printf("Part 2 res: %d\n", cheatSavings(20))
}
