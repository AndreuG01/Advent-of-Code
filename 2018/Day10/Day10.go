package main

import (
	"fmt"
	"os"
	"regexp"
	"strconv"
	"strings"
)

// Each letter is 6 wide and 10 tall, one row after the other
var font = map[string]string{
	"..##.. .#..#. #....# #....# #....# ###### #....# #....# #....# #....#": "A",
	"#####. #....# #....# #....# #####. #....# #....# #....# #....# #####.": "B",
	".####. #....# #..... #..... #..... #..... #..... #..... #....# .####.": "C",
	"###### #..... #..... #..... #####. #..... #..... #..... #..... ######": "E",
	"###### #..... #..... #..... #####. #..... #..... #..... #..... #.....": "F",
	".####. #....# #..... #..... #..... #..### #....# #....# #...## .###.#": "G",
	"#....# #....# #....# #....# ###### #....# #....# #....# #....# #....#": "H",
	"...### ....#. ....#. ....#. ....#. ....#. ....#. #...#. #...#. .###..": "J",
	"#....# #...#. #..#.. #.#... ##.... ##.... #.#... #..#.. #...#. #....#": "K",
	"#..... #..... #..... #..... #..... #..... #..... #..... #..... ######": "L",
	"#....# ##...# ##...# #.#..# #.#..# #..#.# #..#.# #...## #...## #....#": "N",
	"#####. #....# #....# #....# #####. #..... #..... #..... #..... #.....": "P",
	"#####. #....# #....# #....# #####. #..#.. #...#. #...#. #....# #....#": "R",
	"#....# #....# .#..#. .#..#. ..##.. ..##.. .#..#. .#..#. #....# #....#": "X",
	"###### .....# .....# ....#. ...#.. ..#... .#.... #..... #..... ######": "Z",
}

var points [][4]int

func heightAt(second int) int {
	minY, maxY := 1<<60, -(1 << 60)
	for _, p := range points {
		y := p[1] + p[3]*second
		minY, maxY = min(minY, y), max(maxY, y)
	}
	return maxY - minY
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := ""
	part2Res := 0

	// e.g. "position=< 9,  1> velocity=< 0,  2>"
	number := regexp.MustCompile(`-?\d+`)
	for _, line := range strings.Split(fileContent, "\n") {
		var point [4]int
		for i, text := range number.FindAllString(line, -1) {
			point[i], _ = strconv.Atoi(text)
		}
		points = append(points, point)
	}

	// The points come together and then spread again: the message is at the smallest height
	second := 0
	for heightAt(second+1) < heightAt(second) {
		second++
	}
	part2Res = second

	stars := map[[2]int]bool{}
	minX, maxX := 1<<60, -(1 << 60)
	minY, maxY := 1<<60, -(1 << 60)
	for _, p := range points {
		x, y := p[0]+p[2]*second, p[1]+p[3]*second
		stars[[2]int{x, y}] = true
		minX, maxX = min(minX, x), max(maxX, x)
		minY, maxY = min(minY, y), max(maxY, y)
	}

	// Letters are 6 wide with 2 columns between them
	for left := minX; left <= maxX; left += 8 {
		rows := []string{}
		for y := minY; y <= maxY; y++ {
			row := ""
			for x := left; x < left+6; x++ {
				if stars[[2]int{x, y}] {
					row += "#"
				} else {
					row += "."
				}
			}
			rows = append(rows, row)
		}
		letter, known := font[strings.Join(rows, " ")]
		if !known {
			letter = "?"
		}
		part1Res += letter
	}

	fmt.Printf("Part 1 res: %s\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
