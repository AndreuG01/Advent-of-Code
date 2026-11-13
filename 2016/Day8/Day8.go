package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

// The screen shows letters 5 columns wide, the last one usually empty
var font = map[string]string{
	".##..#..#.#..#.####.#..#.#..#.": "A",
	"###..#..#.###..#..#.#..#.###..": "B",
	".##..#..#.#....#....#..#..##..": "C",
	"####.#....###..#....#....####.": "E",
	"####.#....###..#....#....#....": "F",
	".##..#..#.#....#.##.#..#..###.": "G",
	"#..#.#..#.####.#..#.#..#.#..#.": "H",
	".###...#....#....#....#...###.": "I",
	"..##....#....#....#.#..#..##..": "J",
	"#..#.#.#..##...#.#..#.#..#..#.": "K",
	"#....#....#....#....#....####.": "L",
	".##..#..#.#..#.#..#.#..#..##..": "O",
	"###..#..#.#..#.###..#....#....": "P",
	"###..#..#.#..#.###..#.#..#..#.": "R",
	".###.#....#.....##.....#.###..": "S",
	"#..#.#..#.#..#.#..#.#..#..##..": "U",
	"#...##...#.#.#...#....#....#..": "Y",
	"####....#...#...#...#....####.": "Z",
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0
	part2Res := ""

	// The example uses a smaller screen
	width, height := 50, 6
	if strings.Contains(os.Args[1], "example") {
		width, height = 7, 3
	}
	screen := make([][]bool, height)
	for row := range screen {
		screen[row] = make([]bool, width)
	}

	for _, line := range strings.Split(fileContent, "\n") {
		words := strings.Split(line, " ")
		if words[0] == "rect" {
			// e.g. "rect 3x2"
			sizes := strings.Split(words[1], "x")
			wide, _ := strconv.Atoi(sizes[0])
			tall, _ := strconv.Atoi(sizes[1])
			for row := 0; row < tall; row++ {
				for col := 0; col < wide; col++ {
					screen[row][col] = true
				}
			}
			continue
		}

		index, _ := strconv.Atoi(words[2][2:])
		by, _ := strconv.Atoi(words[4])
		if words[1] == "row" {
			// e.g. "rotate row y=0 by 4"
			old := append([]bool{}, screen[index]...)
			for col := 0; col < width; col++ {
				screen[index][col] = old[((col-by)%width+width)%width]
			}
		} else {
			// e.g. "rotate column x=1 by 1"
			column := make([]bool, height)
			for row := 0; row < height; row++ {
				column[row] = screen[row][index]
			}
			for row := 0; row < height; row++ {
				screen[row][index] = column[((row-by)%height+height)%height]
			}
		}
	}

	for _, row := range screen {
		for _, lit := range row {
			if lit {
				part1Res++
			}
		}
	}

	for start := 0; start < width-4; start += 5 {
		shape := ""
		for row := 0; row < height; row++ {
			for col := start; col < start+5; col++ {
				if screen[row][col] {
					shape += "#"
				} else {
					shape += "."
				}
			}
		}
		if letter, found := font[shape]; found {
			part2Res += letter
		} else {
			part2Res += "?"
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %s\n", part2Res)
}
