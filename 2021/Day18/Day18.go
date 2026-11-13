package main

import (
	"fmt"
	"os"
	"slices"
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

// A number is stored as its regular numbers in order, each with its depth
type regular struct {
	value, depth int
}

func parseNumber(line string) []regular {
	number := []regular{}
	depth := 0
	for _, char := range line {
		switch char {
		case '[':
			depth++
		case ']':
			depth--
		case ',':
		default:
			number = append(number, regular{int(char - '0'), depth})
		}
	}
	return number
}

func explode(number *[]regular) bool {
	values := *number
	for i := 0; i < len(values)-1; i++ {
		if values[i].depth > 4 {
			left := values[i].value
			right := values[i+1].value
			if i > 0 {
				values[i-1].value += left
			}
			if i+2 < len(values) {
				values[i+2].value += right
			}
			*number = slices.Replace(values, i, i+2, regular{0, 4})
			return true
		}
	}
	return false
}

func split(number *[]regular) bool {
	values := *number
	for i, element := range values {
		if element.value >= 10 {
			*number = slices.Replace(values, i, i+1,
				regular{element.value / 2, element.depth + 1},
				regular{element.value - element.value/2, element.depth + 1})
			return true
		}
	}
	return false
}

func add(first []regular, second []regular) []regular {
	number := []regular{}
	for _, element := range append(slices.Clone(first), second...) {
		number = append(number, regular{element.value, element.depth + 1})
	}
	// Explodes always go first, splits only when there is nothing to explode
	for explode(&number) || split(&number) {
	}
	return number
}

func magnitude(original []regular) int {
	number := slices.Clone(original)
	for len(number) > 1 {
		// The deepest numbers always come in pairs
		deepest := 0
		for _, element := range number {
			deepest = max(deepest, element.depth)
		}
		for i := 0; i < len(number)-1; i++ {
			if number[i].depth == deepest && number[i+1].depth == deepest {
				number = slices.Replace(number, i, i+2, regular{3*number[i].value + 2*number[i+1].value, deepest - 1})
				break
			}
		}
	}
	return number[0].value
}

func main() {
	fileContent := readLines(os.Args[1])

	numbers := [][]regular{}
	for _, line := range fileContent {
		numbers = append(numbers, parseNumber(line))
	}

	total := numbers[0]
	for _, number := range numbers[1:] {
		total = add(total, number)
	}

	part1Res := magnitude(total)
	part2Res := 0
	for i, first := range numbers {
		for j, second := range numbers {
			if i != j {
				part2Res = max(part2Res, magnitude(add(first, second)))
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
