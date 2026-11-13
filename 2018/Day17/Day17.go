package main

import (
	"fmt"
	"os"
	"regexp"
	"strconv"
	"strings"
)

// '#' clay, '|' water passing through, '~' water at rest
var ground = map[[2]int]byte{}

func at(x int, y int) byte {
	return ground[[2]int{x, y}]
}

func solid(x int, y int) bool {
	return at(x, y) == '#' || at(x, y) == '~'
}

// Walk sideways on top of something solid.
// Returns the last x reached and whether a wall stopped the water
func spread(x int, y int, step int) (int, bool) {
	for {
		if at(x+step, y) == '#' {
			return x, true
		}
		x += step
		if !solid(x, y+1) {
			return x, false
		}
	}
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

	number := regexp.MustCompile(`\d+`)
	for _, line := range strings.Split(fileContent, "\n") {
		values := []int{}
		for _, text := range number.FindAllString(line, -1) {
			value, _ := strconv.Atoi(text)
			values = append(values, value)
		}
		first, low, high := values[0], values[1], values[2]
		for other := low; other <= high; other++ {
			if line[0] == 'x' {
				ground[[2]int{first, other}] = '#'
			} else {
				ground[[2]int{other, first}] = '#'
			}
		}
	}

	minY, maxY := 1<<60, -(1 << 60)
	for position := range ground {
		minY, maxY = min(minY, position[1]), max(maxY, position[1])
	}

	sources := [][2]int{{500, 0}}
	for len(sources) > 0 {
		x, y := sources[len(sources)-1][0], sources[len(sources)-1][1]
		sources = sources[:len(sources)-1]

		// Fall until landing on something, or leaving the map
		for y < maxY && !solid(x, y+1) && at(x, y+1) != '|' {
			y++
			ground[[2]int{x, y}] = '|'
		}
		if y >= maxY || at(x, y+1) == '|' {
			continue
		}

		// Fill row by row until the water finds a way out
		var left, right int
		var leftWall, rightWall bool
		for {
			left, leftWall = spread(x, y, -1)
			right, rightWall = spread(x, y, 1)
			fill := byte('|')
			if leftWall && rightWall {
				fill = '~'
			}
			for column := left; column <= right; column++ {
				ground[[2]int{column, y}] = fill
			}
			if fill == '|' {
				break
			}
			y--
		}

		if !leftWall {
			sources = append(sources, [2]int{left, y})
		}
		if !rightWall {
			sources = append(sources, [2]int{right, y})
		}
	}

	for position, cell := range ground {
		if minY <= position[1] && position[1] <= maxY {
			if cell == '|' || cell == '~' {
				part1Res++
			}
			if cell == '~' {
				part2Res++
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
