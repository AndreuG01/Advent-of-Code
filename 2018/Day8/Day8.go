package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

var numbers []int

// Returns (position after the node, sum of its metadata, value of the node)
func readNode(pos int) (int, int, int) {
	numChildren, numMetadata := numbers[pos], numbers[pos+1]
	pos += 2

	metadataSum := 0
	childValues := []int{}
	for i := 0; i < numChildren; i++ {
		var childSum, childValue int
		pos, childSum, childValue = readNode(pos)
		metadataSum += childSum
		childValues = append(childValues, childValue)
	}

	value := 0
	for _, m := range numbers[pos : pos+numMetadata] {
		metadataSum += m
		if numChildren == 0 {
			value += m
		} else if 1 <= m && m <= numChildren {
			// Metadata entries are 1-based indexes; the ones out of range count as 0
			value += childValues[m-1]
		}
	}

	return pos + numMetadata, metadataSum, value
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	for _, text := range strings.Fields(fileContent) {
		number, _ := strconv.Atoi(text)
		numbers = append(numbers, number)
	}

	_, part1Res, part2Res := readNode(0)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
