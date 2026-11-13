package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func parsePoint(text string) (int, int) {
	nums := strings.Split(text, ",")
	x, _ := strconv.Atoi(nums[0])
	y, _ := strconv.Atoi(nums[1])
	return x, y
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.Split(strings.TrimSpace(string(data)), "\n")

	var points [1000][1000]int
	var points2 [1000][1000]int

	for _, line := range fileContent {
		elems := strings.Split(line, " ")
		var action string
		var fX, fY, tX, tY int
		if len(elems) == 4 {
			action = "toggle"
			fX, fY = parsePoint(elems[1])
			tX, tY = parsePoint(elems[3])
		} else {
			action = elems[1]
			fX, fY = parsePoint(elems[2])
			tX, tY = parsePoint(elems[4])
		}

		for x := fX; x <= tX; x++ {
			for y := fY; y <= tY; y++ {
				switch action {
				case "off":
					points[x][y] = 0
					points2[x][y] = max(0, points2[x][y]-1)
				case "on":
					points[x][y] = 1
					points2[x][y]++
				default:
					points[x][y] = 1 - points[x][y]
					points2[x][y] += 2
				}
			}
		}
	}

	part1Res := 0
	part2Res := 0
	for x := range points {
		for y := range points[x] {
			part1Res += points[x][y]
			part2Res += points2[x][y]
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
