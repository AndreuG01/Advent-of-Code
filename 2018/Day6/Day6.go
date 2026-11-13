package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func abs(value int) int {
	if value < 0 {
		return -value
	}
	return value
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0
	part2Res := 0

	coordinates := [][2]int{}
	for _, line := range strings.Split(fileContent, "\n") {
		parts := strings.Split(line, ", ")
		x, _ := strconv.Atoi(parts[0])
		y, _ := strconv.Atoi(parts[1])
		coordinates = append(coordinates, [2]int{x, y})
	}

	// The example uses a smaller limit than the real input
	maxTotal := 10000
	if strings.Contains(os.Args[1], "example") {
		maxTotal = 32
	}

	minX, maxX := coordinates[0][0], coordinates[0][0]
	minY, maxY := coordinates[0][1], coordinates[0][1]
	for _, c := range coordinates {
		minX, maxX = min(minX, c[0]), max(maxX, c[0])
		minY, maxY = min(minY, c[1]), max(maxY, c[1])
	}

	areas := make([]int, len(coordinates))
	infinite := make([]bool, len(coordinates))
	for x := minX; x <= maxX; x++ {
		for y := minY; y <= maxY; y++ {
			closest := 1 << 60
			owner := -1
			totalDistance := 0
			for i, c := range coordinates {
				distance := abs(x-c[0]) + abs(y-c[1])
				totalDistance += distance
				if distance < closest {
					closest = distance
					owner = i
				} else if distance == closest {
					owner = -1
				}
			}

			if totalDistance < maxTotal {
				part2Res++
			}

			if owner >= 0 {
				areas[owner]++
				// An area that reaches the border keeps growing outside of it
				if x == minX || x == maxX || y == minY || y == maxY {
					infinite[owner] = true
				}
			}
		}
	}

	for i, area := range areas {
		if !infinite[i] {
			part1Res = max(part1Res, area)
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
