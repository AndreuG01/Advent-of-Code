package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

// The screen shows letters 4 wide and 6 tall, with 1 empty column between them
var font = map[string]string{
	".##.#..##..######..##..#": "A", "###.#..####.#..##..####.": "B",
	".##.#..##...#...#..#.##.": "C", "#####...###.#...#...####": "E",
	"#####...###.#...#...#...": "F", ".##.#..##...#.###..#.###": "G",
	"#..##..######..##..##..#": "H", "..##...#...#...##..#.##.": "J",
	"#..##.#.##..#.#.#.#.#..#": "K", "#...#...#...#...#...####": "L",
	".##.#..##..##..##..#.##.": "O", "###.#..##..####.#...#...": "P",
	"###.#..##..####.#.#.#..#": "R", ".####...#....##....####.": "S",
	"#..##..##..##..##..#.##.": "U", "####...#..#..#..#...####": "Z",
}

var screen [6][40]byte
var cycles = 0
var targetCycles = 20
var numRegister = 1
var part1Res = 0

func readLetters() string {
	letters := ""
	for start := 0; start < 40; start += 5 {
		shape := ""
		for _, row := range screen {
			shape += string(row[start : start+4])
		}
		if letter, found := font[shape]; found {
			letters += letter
		} else {
			letters += "?"
		}
	}
	return letters
}

func tick() {
	cycles++
	row := (cycles - 1) / 40 % 6
	column := (cycles - 1) % 40
	if column-numRegister >= -1 && column-numRegister <= 1 {
		screen[row][column] = '#'
	}
	if cycles == targetCycles {
		part1Res += cycles * numRegister
		targetCycles += 40
	}
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}

	for i := range screen {
		for j := range screen[i] {
			screen[i][j] = '.'
		}
	}

	for _, line := range strings.Split(strings.TrimSpace(string(data)), "\n") {
		if strings.HasPrefix(line, "addx") {
			tick()
			tick()
			value, _ := strconv.Atoi(strings.Split(line, " ")[1])
			numRegister += value
		} else {
			tick()
		}
	}

	part2Res := readLetters()

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %s\n", part2Res)
}
