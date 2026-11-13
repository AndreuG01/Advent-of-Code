package main

import (
	"fmt"
	"os"
	"regexp"
	"strconv"
	"strings"
)

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0
	part2Res := 0

	// e.g. "#123 @ 3,2: 5x4" -> [123, 3, 2, 5, 4]
	number := regexp.MustCompile(`\d+`)
	claims := [][]int{}
	for _, line := range strings.Split(fileContent, "\n") {
		claim := []int{}
		for _, text := range number.FindAllString(line, -1) {
			value, _ := strconv.Atoi(text)
			claim = append(claim, value)
		}
		claims = append(claims, claim)
	}

	fabric := map[[2]int]int{}
	for _, claim := range claims {
		left, top, width, height := claim[1], claim[2], claim[3], claim[4]
		for x := left; x < left+width; x++ {
			for y := top; y < top+height; y++ {
				fabric[[2]int{x, y}]++
			}
		}
	}

	for _, count := range fabric {
		if count >= 2 {
			part1Res++
		}
	}

	for _, claim := range claims {
		left, top, width, height := claim[1], claim[2], claim[3], claim[4]
		alone := true
		for x := left; x < left+width; x++ {
			for y := top; y < top+height; y++ {
				if fabric[[2]int{x, y}] != 1 {
					alone = false
				}
			}
		}
		if alone {
			part2Res = claim[0]
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
