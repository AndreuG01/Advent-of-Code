package main

import (
	"fmt"
	"os"
	"sort"
	"strings"
)

func readLines(path string) []string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.Split(strings.TrimRight(string(data), "\n"), "\n")
}

var allPoints [][]int
var numRows, numColumns int
var visited = map[[2]int]bool{}

func neighbors(row int, column int) [][2]int {
	points := [][2]int{}
	for _, point := range [][2]int{{row, column - 1}, {row, column + 1}, {row - 1, column}, {row + 1, column}} {
		if point[0] >= 0 && point[0] < numRows && point[1] >= 0 && point[1] < numColumns {
			points = append(points, point)
		}
	}
	return points
}

func sizeBassin(row int, column int) int {
	if allPoints[row][column] == 9 || visited[[2]int{row, column}] {
		return 0
	}
	visited[[2]int{row, column}] = true
	size := 1
	for _, point := range neighbors(row, column) {
		size += sizeBassin(point[0], point[1])
	}
	return size
}

func main() {
	fileContent := readLines(os.Args[1])

	for _, line := range fileContent {
		row := []int{}
		for _, char := range line {
			row = append(row, int(char-'0'))
		}
		allPoints = append(allPoints, row)
	}
	numRows = len(allPoints)
	numColumns = len(allPoints[0])

	part1Res := 0
	bassinSizes := []int{}

	for row := 0; row < numRows; row++ {
		for column := 0; column < numColumns; column++ {
			currentPoint := allPoints[row][column]
			lowest := true
			for _, point := range neighbors(row, column) {
				if currentPoint >= allPoints[point[0]][point[1]] {
					lowest = false
				}
			}
			if lowest {
				part1Res += currentPoint + 1
				bassinSizes = append(bassinSizes, sizeBassin(row, column))
			}
		}
	}

	sort.Ints(bassinSizes)
	last := len(bassinSizes) - 1
	part2Res := bassinSizes[last] * bassinSizes[last-1] * bassinSizes[last-2]

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
