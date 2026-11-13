package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

const modulus = 20201227

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	lines := strings.Split(fileContent, "\n")
	cardKey, _ := strconv.Atoi(lines[0])
	doorKey, _ := strconv.Atoi(lines[1])

	// The card's loop size is how many times 7 has to be transformed to get its key.
	// The door's key is transformed the same number of times along the way
	part1Res := 1
	part2Res := 0
	value := 1
	for value != cardKey {
		value = value * 7 % modulus
		part1Res = part1Res * doorKey % modulus
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
