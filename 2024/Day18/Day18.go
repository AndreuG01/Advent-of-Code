package main

import (
	"fmt"
	"os"
	"strconv"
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

type Pos [2]int

// Number of tiles of the shortest path, or 0 if there is no path
func bfsPath(blockedPositions []Pos, dims int) int {
	tiles := make([][]int, dims) // Tiles on the way here, -1 if blocked
	for x := range tiles {
		tiles[x] = make([]int, dims)
	}
	for _, pos := range blockedPositions {
		tiles[pos[0]][pos[1]] = -1
	}

	queue := []Pos{{0, 0}}
	tiles[0][0] = 1
	for len(queue) > 0 {
		x, y := queue[0][0], queue[0][1]
		queue = queue[1:]
		if x == dims-1 && y == dims-1 {
			return tiles[x][y]
		}
		for _, direction := range []Pos{{-1, 0}, {1, 0}, {0, -1}, {0, 1}} {
			nx, ny := x+direction[0], y+direction[1]
			if nx >= 0 && nx < dims && ny >= 0 && ny < dims && tiles[nx][ny] == 0 {
				tiles[nx][ny] = tiles[x][y] + 1
				queue = append(queue, Pos{nx, ny})
			}
		}
	}
	return 0
}

func main() {
	fileContent := readLines(os.Args[1])

	numBytes := 1024
	var blockedPositions, part1BlockedPositions []Pos
	for i, line := range fileContent {
		parts := strings.Split(line, ",")
		y, _ := strconv.Atoi(parts[0])
		x, _ := strconv.Atoi(parts[1])
		blockedPositions = append(blockedPositions, Pos{x, y})
		if i <= numBytes {
			part1BlockedPositions = append(part1BlockedPositions, Pos{x, y})
		}
	}

	dims := 71
	part1Res := bfsPath(part1BlockedPositions, dims) - 1

	// Binary search for part 2, to do a "speeded up brute force approach"
	left, right := 0, len(blockedPositions)-1
	firstFailure := -1
	for left <= right {
		idx := left + (right-left)/2
		if bfsPath(blockedPositions[:idx], dims) > 0 {
			left = idx + 1
		} else {
			firstFailure = idx
			right = idx - 1
		}
	}

	// Without any failure the index counts from the end, as a negative index does in Python
	last := firstFailure - 1
	if last < 0 {
		last += len(blockedPositions)
	}
	firstPos := blockedPositions[last]

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d,%d\n", firstPos[1], firstPos[0])
}
