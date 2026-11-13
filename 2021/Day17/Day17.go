package main

import (
	"fmt"
	"os"
	"regexp"
	"strconv"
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

var target []int

func launch(velocityX int, velocityY int) int {
	// Returns the highest y reached, or -1 if the probe never stops inside the target
	x := 0
	y := 0
	highest := 0
	for x <= target[1] && y >= target[2] {
		x += velocityX
		y += velocityY
		highest = max(highest, y)
		if target[0] <= x && x <= target[1] && target[2] <= y && y <= target[3] {
			return highest
		}
		velocityX = max(velocityX-1, 0)
		velocityY--
	}
	return -1
}

func main() {
	fileContent := readLines(os.Args[1])

	// "target area: x=20..30, y=-10..-5"
	for _, field := range regexp.MustCompile(`-?\d+`).FindAllString(fileContent[0], -1) {
		number, _ := strconv.Atoi(field)
		target = append(target, number)
	}

	part1Res := 0
	part2Res := 0

	for velocityX := 1; velocityX <= target[1]; velocityX++ {
		// Going up, the probe comes back to y = 0 with the same speed, so a bigger velocityY overshoots
		for velocityY := target[2]; velocityY <= -target[2]; velocityY++ {
			highest := launch(velocityX, velocityY)
			if highest != -1 {
				part1Res = max(part1Res, highest)
				part2Res++
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
