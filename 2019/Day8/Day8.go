package main

import (
	"fmt"
	"math"
	"os"
	"strings"
)

func readInput(path string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimSpace(string(data))
}

var font = map[string]string{
	".##.#..##..######..##..#": "A", "###.#..####.#..##..####.": "B", ".##.#..##...#...#..#.##.": "C",
	"#####...###.#...#...####": "E", "#####...###.#...#...#...": "F", ".##.#..##...#.###..#.###": "G",
	"#..##..######..##..##..#": "H", ".###..#...#...#...#..###": "I", "..##...#...#...##..#.##.": "J",
	"#..##.#.##..#.#.#.#.#..#": "K", "#...#...#...#...#...####": "L", ".##.#..##..##..##..#.##.": "O",
	"###.#..##..####.#...#...": "P", "###.#..##..####.#.#.#..#": "R", ".####...#....##....####.": "S",
	"#..##..##..##..##..#.##.": "U", "#...#....#.#..#...#...#.": "Y", "####...#..#..#..#...####": "Z",
}

func readLetters(image []string) string {
	// Letters are 4 wide and 6 tall, with 1 empty column between them
	letters := ""
	for start := 0; start < len(image[0]); start += 5 {
		shape := ""
		for _, row := range image {
			for i := start; i < start+4; i++ {
				if i < len(row) {
					shape += string(row[i])
				} else {
					shape += "."
				}
			}
		}
		if strings.Contains(shape, "#") {
			if letter, found := font[shape]; found {
				letters += letter
			} else {
				letters += "?"
			}
		}
	}
	return letters
}

func main() {
	fileContent := readInput(os.Args[1])

	part1Res := 0
	part2Res := "0"

	// The example image is 2x2, the real one 25x6
	width, height := 2, 2
	if len(fileContent) >= 150 {
		width, height = 25, 6
	}
	size := width * height
	layers := []string{}
	for i := 0; i < len(fileContent); i += size {
		layers = append(layers, fileContent[i:min(i+size, len(fileContent))])
	}

	fewestZeros := math.MaxInt
	for _, layer := range layers {
		if zeros := strings.Count(layer, "0"); zeros < fewestZeros {
			fewestZeros = zeros
			part1Res = strings.Count(layer, "1") * strings.Count(layer, "2")
		}
	}

	// The first layer that isn't transparent (2) gives the colour of each pixel
	pixels := ""
	for i := 0; i < size; i++ {
		for _, layer := range layers {
			if layer[i] != '2' {
				if layer[i] == '1' {
					pixels += "#"
				} else {
					pixels += "."
				}
				break
			}
		}
	}
	image := []string{}
	for i := 0; i < size; i += width {
		image = append(image, pixels[i:i+width])
	}
	if height == 6 {
		part2Res = readLetters(image)
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %s\n", part2Res)
}
