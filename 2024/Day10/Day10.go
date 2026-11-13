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

var grid []string

// Returns how many paths reach a 9 from (x, y), noting which 9s they end in
func findAllPaths(x, y int, destinations map[[2]int]bool) int {
	if grid[x][y] == '9' {
		destinations[[2]int{x, y}] = true
		return 1
	}
	paths := 0
	for _, offset := range [][2]int{{-1, 0}, {1, 0}, {0, -1}, {0, 1}} {
		nx, ny := x+offset[0], y+offset[1]
		if nx >= 0 && nx < len(grid) && ny >= 0 && ny < len(grid[0]) && int(grid[nx][ny])-int(grid[x][y]) == 1 {
			paths += findAllPaths(nx, ny, destinations)
		}
	}
	return paths
}

func main() {
	grid = readLines(os.Args[1])

	part1Res := 0
	part2Res := 0
	for i := range grid {
		for j := range grid[0] {
			if grid[i][j] == '0' {
				destinations := map[[2]int]bool{}
				part2Res += findAllPaths(i, j, destinations)
				part1Res += len(destinations)
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
