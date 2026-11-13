package main

import (
	"fmt"
	"math"
	"os"
	"strconv"
	"strings"
)

func readInput(path string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimSpace(string(data))
}

var directions = map[byte][2]int{'R': {1, 0}, 'L': {-1, 0}, 'U': {0, 1}, 'D': {0, -1}}

func abs(value int) int {
	if value < 0 {
		return -value
	}
	return value
}

func wirePoints(path string) map[[2]int]int {
	// points[{x, y}] = the steps needed to reach that point for the first time
	points := map[[2]int]int{}
	x, y, steps := 0, 0, 0
	for _, move := range strings.Split(path, ",") {
		direction := directions[move[0]]
		length, _ := strconv.Atoi(move[1:])
		for i := 0; i < length; i++ {
			x += direction[0]
			y += direction[1]
			steps++
			if _, found := points[[2]int{x, y}]; !found {
				points[[2]int{x, y}] = steps
			}
		}
	}
	return points
}

func main() {
	fileContent := readInput(os.Args[1])

	part1Res := math.MaxInt
	part2Res := math.MaxInt

	paths := strings.Split(fileContent, "\n")
	first := wirePoints(paths[0])
	second := wirePoints(paths[1])

	for point, firstSteps := range first {
		if secondSteps, found := second[point]; found {
			part1Res = min(part1Res, abs(point[0])+abs(point[1]))
			part2Res = min(part2Res, firstSteps+secondSteps)
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
