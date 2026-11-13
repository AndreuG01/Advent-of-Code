package main

import (
	"bytes"
	"fmt"
	"os"
	"slices"
	"strconv"
	"strings"
)

func rotateLeft(chars []byte, steps int) []byte {
	steps = (steps%len(chars) + len(chars)) % len(chars)
	return append(slices.Clone(chars[steps:]), chars[:steps]...)
}

func rotateOnLetter(chars []byte, letter byte) []byte {
	index := bytes.IndexByte(chars, letter)
	steps := 1 + index
	if index >= 4 {
		steps++
	}
	return rotateLeft(chars, -steps)
}

func move(chars []byte, from, to int) []byte {
	letter := chars[from]
	chars = slices.Delete(slices.Clone(chars), from, from+1)
	return slices.Insert(chars, to, letter)
}

func apply(original []byte, words []string) []byte {
	chars := slices.Clone(original)
	number := func(i int) int {
		res, _ := strconv.Atoi(words[i])
		return res
	}

	if words[0] == "swap" && words[1] == "position" {
		x, y := number(2), number(5)
		chars[x], chars[y] = chars[y], chars[x]
	} else if words[0] == "swap" {
		x, y := bytes.IndexByte(chars, words[2][0]), bytes.IndexByte(chars, words[5][0])
		chars[x], chars[y] = chars[y], chars[x]
	} else if words[0] == "rotate" && words[1] == "based" {
		chars = rotateOnLetter(chars, words[6][0])
	} else if words[0] == "rotate" {
		steps := number(2)
		if words[1] != "left" {
			steps = -steps
		}
		chars = rotateLeft(chars, steps)
	} else if words[0] == "reverse" {
		slices.Reverse(chars[number(2) : number(4)+1])
	} else { // move
		chars = move(chars, number(2), number(5))
	}
	return chars
}

func undo(chars []byte, words []string) []byte {
	if words[0] == "rotate" && words[1] == "based" {
		// No direct inverse: look for the rotation that would have given this
		for steps := 0; steps < len(chars); steps++ {
			candidate := rotateLeft(chars, steps)
			if bytes.Equal(rotateOnLetter(candidate, words[6][0]), chars) {
				return candidate
			}
		}
	} else if words[0] == "rotate" {
		steps, _ := strconv.Atoi(words[2])
		if words[1] == "left" {
			steps = -steps
		}
		return rotateLeft(chars, steps)
	} else if words[0] == "move" {
		x, _ := strconv.Atoi(words[2])
		y, _ := strconv.Atoi(words[5])
		return move(chars, y, x)
	}
	return apply(chars, words) // swaps and reversals undo themselves
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	// The example scrambles a shorter password
	password, scrambled := "abcdefgh", "fbgdceah"
	if strings.Contains(os.Args[1], "example") {
		password, scrambled = "abcde", "decab"
	}

	operations := [][]string{}
	for _, line := range strings.Split(fileContent, "\n") {
		operations = append(operations, strings.Split(line, " "))
	}

	chars := []byte(password)
	for _, words := range operations {
		chars = apply(chars, words)
	}
	part1Res := string(chars)

	chars = []byte(scrambled)
	for i := len(operations) - 1; i >= 0; i-- {
		chars = undo(chars, operations[i])
	}
	part2Res := string(chars)

	fmt.Printf("Part 1 res: %s\n", part1Res)
	fmt.Printf("Part 2 res: %s\n", part2Res)
}
