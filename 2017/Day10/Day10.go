package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func readInput() string {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimSpace(string(data))
}

func knotRound(marks []int, lengths []int, position int, skip int) (int, int) {
	size := len(marks)
	for _, length := range lengths {
		for i := 0; i < length/2; i++ {
			a := (position + i) % size
			b := (position + length - 1 - i) % size
			marks[a], marks[b] = marks[b], marks[a]
		}
		position = (position + length + skip) % size
		skip++
	}
	return position, skip
}

func newMarks(size int) []int {
	marks := make([]int, size)
	for i := range marks {
		marks[i] = i
	}
	return marks
}

func knotHash(text string) string {
	lengths := []int{}
	for i := 0; i < len(text); i++ {
		lengths = append(lengths, int(text[i]))
	}
	lengths = append(lengths, 17, 31, 73, 47, 23)
	marks := newMarks(256)
	position := 0
	skip := 0
	for round := 0; round < 64; round++ {
		position, skip = knotRound(marks, lengths, position, skip)
	}

	hashText := ""
	for block := 0; block < 256; block += 16 {
		dense := 0
		for _, mark := range marks[block : block+16] {
			dense ^= mark
		}
		hashText += fmt.Sprintf("%02x", dense)
	}
	return hashText
}

func main() {
	fileContent := readInput()

	// The example uses a list of 5 marks instead of 256
	size := 256
	if strings.Contains(os.Args[1], "example") {
		size = 5
	}

	lengths := []int{}
	for _, field := range strings.Split(fileContent, ",") {
		value, _ := strconv.Atoi(field)
		lengths = append(lengths, value)
	}
	marks := newMarks(size)
	knotRound(marks, lengths, 0, 0)
	part1Res := marks[0] * marks[1]

	part2Res := knotHash(fileContent)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %s\n", part2Res)
}
