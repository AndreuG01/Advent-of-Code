package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

const size = 300

var serial int

// sums[y][x] = total power of the rectangle from (1, 1) to (x, y), so that the
// total of any square takes four lookups
var sums [size + 1][size + 1]int

func powerLevel(x int, y int) int {
	rackId := x + 10
	power := (rackId*y + serial) * rackId
	return (power/100)%10 - 5
}

func bestSquare(square int) (int, int, int) {
	bestTotal, bestX, bestY := -1000000000, 0, 0
	for y := 1; y <= size-square+1; y++ {
		for x := 1; x <= size-square+1; x++ {
			total := sums[y+square-1][x+square-1] - sums[y-1][x+square-1] - sums[y+square-1][x-1] + sums[y-1][x-1]
			if total > bestTotal {
				bestTotal, bestX, bestY = total, x, y
			}
		}
	}
	return bestTotal, bestX, bestY
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part2Res := ""

	serial, _ = strconv.Atoi(fileContent)

	for y := 1; y <= size; y++ {
		for x := 1; x <= size; x++ {
			sums[y][x] = powerLevel(x, y) + sums[y-1][x] + sums[y][x-1] - sums[y-1][x-1]
		}
	}

	_, x, y := bestSquare(3)
	part1Res := fmt.Sprintf("%d,%d", x, y)

	bestTotal := -1000000000
	for square := 1; square <= size; square++ {
		total, x, y := bestSquare(square)
		if total > bestTotal {
			bestTotal = total
			part2Res = fmt.Sprintf("%d,%d,%d", x, y, square)
		}
	}

	fmt.Printf("Part 1 res: %s\n", part1Res)
	fmt.Printf("Part 2 res: %s\n", part2Res)
}
