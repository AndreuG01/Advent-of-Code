package main

import (
	"fmt"
	"os"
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

var font = map[string]string{
	".##.#..##..######..##..#": "A", "###.#..####.#..##..####.": "B", ".##.#..##...#...#..#.##.": "C",
	"#####...###.#...#...####": "E", "#####...###.#...#...#...": "F", ".##.#..##...#.###..#.###": "G",
	"#..##..######..##..##..#": "H", "..##...#...#...##..#.##.": "J", "#..##.#.##..#.#.#.#.#..#": "K",
	"#...#...#...#...#...####": "L", ".##.#..##..##..##..#.##.": "O", "###.#..##..####.#...#...": "P",
	"###.#..##..####.#.#.#..#": "R", ".####...#....##....####.": "S", "#..##..##..##..##..#.##.": "U",
	"####...#..#..#..#...####": "Z",
}

func foldMatrix(matrix [][]int, axis string, foldCoordinate int) {
	biggestRow := len(matrix)
	biggestColumn := len(matrix[0])
	if axis == "y" {
		// Horizontal fold
		correspondingRow := foldCoordinate - 1
		for row := foldCoordinate + 1; row < biggestRow; row++ {
			for column := 0; column < biggestColumn; column++ {
				if matrix[row][column] == 1 {
					matrix[correspondingRow][column] = 1
				}
			}
			correspondingRow--
		}
		for row := foldCoordinate; row < biggestRow; row++ {
			matrix[row] = make([]int, biggestColumn)
		}
	} else {
		// Vertical fold
		for row := 0; row < biggestRow; row++ {
			correspondingColumn := foldCoordinate - 1
			for column := foldCoordinate + 1; column < biggestColumn; column++ {
				if matrix[row][column] == 1 {
					matrix[row][correspondingColumn] = 1
				}
				correspondingColumn--
			}
			for column := foldCoordinate; column < biggestColumn; column++ {
				matrix[row][column] = 0
			}
		}
	}
}

func readLetters(matrix [][]int) string {
	// The folded paper shows letters 4 wide and 6 tall, with 1 empty column between them
	letters := ""
	for start := 0; start < len(matrix[0])-3; start += 5 {
		shape := ""
		for row := 0; row < 6; row++ {
			for column := start; column < start+4; column++ {
				if matrix[row][column] == 1 {
					shape += "#"
				} else {
					shape += "."
				}
			}
		}
		if strings.Contains(shape, "#") {
			letter, found := font[shape]
			if !found {
				letter = "?"
			}
			letters += letter
		}
	}
	return letters
}

func main() {
	fileContent := readLines(os.Args[1])

	// A white line separates the coordinates and the fold instructions
	separator := 0
	for fileContent[separator] != "" {
		separator++
	}

	allPoints := [][2]int{}
	biggestColumn := 0
	biggestRow := 0
	for _, line := range fileContent[:separator] {
		parts := strings.Split(line, ",")
		column, _ := strconv.Atoi(parts[0])
		row, _ := strconv.Atoi(parts[1])
		allPoints = append(allPoints, [2]int{column, row})
		biggestColumn = max(biggestColumn, column)
		biggestRow = max(biggestRow, row)
	}

	matrix := make([][]int, biggestRow+1)
	for row := range matrix {
		matrix[row] = make([]int, biggestColumn+1)
	}
	for _, point := range allPoints {
		matrix[point[1]][point[0]] = 1
	}

	part1Res := 0
	for i, line := range fileContent[separator+1:] {
		words := strings.Split(line, " ")
		parts := strings.Split(words[len(words)-1], "=")
		value, _ := strconv.Atoi(parts[1])
		foldMatrix(matrix, parts[0], value)
		if i == 0 {
			for _, row := range matrix {
				for _, cell := range row {
					part1Res += cell
				}
			}
		}
	}

	part2Res := readLetters(matrix)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %s\n", part2Res)
}
