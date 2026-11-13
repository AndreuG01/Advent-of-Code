package main

import (
	"fmt"
	"os"
	"slices"
	"strconv"
	"strings"
)

type Lens struct {
	label       string
	focalLength int
}

func getHash(input string) int {
	res := 0
	for i := 0; i < len(input); i++ {
		res += int(input[i])
		res *= 17
		res %= 256
	}
	return res
}

func part1(input []string) int {
	res := 0
	for _, text := range input {
		res += getHash(text)
	}
	return res
}

func part2(input []string) int {
	boxes := make([][]Lens, 256)

	for _, text := range input {
		if boxStr, focalLengthText, isSet := strings.Cut(text, "="); isSet {
			focalLength, _ := strconv.Atoi(focalLengthText)
			currBox := getHash(boxStr)
			pos := slices.IndexFunc(boxes[currBox], func(elem Lens) bool { return elem.label == boxStr })
			if pos >= 0 {
				boxes[currBox][pos].focalLength = focalLength
			} else {
				boxes[currBox] = append(boxes[currBox], Lens{boxStr, focalLength})
			}
		} else {
			boxStr, _, _ := strings.Cut(text, "-")
			currBox := getHash(boxStr)
			boxes[currBox] = slices.DeleteFunc(boxes[currBox], func(elem Lens) bool { return elem.label == boxStr })
		}
	}

	res := 0
	for key, val := range boxes {
		for pos, elem := range val {
			res += (key + 1) * (pos + 1) * elem.focalLength
		}
	}
	return res
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	stringsList := strings.Split(strings.TrimSpace(string(data)), ",")

	fmt.Printf("Part 1 res: %d\n", part1(stringsList))
	fmt.Printf("Part 2 res: %d\n", part2(stringsList))
}
