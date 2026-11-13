package main

import (
	"fmt"
	"os"
	"strings"
)

func hasAbba(text string) bool {
	for i := 0; i+3 < len(text); i++ {
		if text[i] == text[i+3] && text[i+1] == text[i+2] && text[i] != text[i+1] {
			return true
		}
	}
	return false
}

func supportsTls(supernets, hypernets []string) bool {
	for _, part := range hypernets {
		if hasAbba(part) {
			return false
		}
	}
	for _, part := range supernets {
		if hasAbba(part) {
			return true
		}
	}
	return false
}

func supportsSsl(supernets, hypernets []string) bool {
	for _, part := range supernets {
		for i := 0; i+2 < len(part); i++ {
			a, b, c := part[i], part[i+1], part[i+2]
			if a == c && a != b {
				bab := string([]byte{b, a, b})
				for _, hypernet := range hypernets {
					if strings.Contains(hypernet, bab) {
						return true
					}
				}
			}
		}
	}
	return false
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0
	part2Res := 0

	for _, line := range strings.Split(fileContent, "\n") {
		// Splitting on the brackets leaves the hypernet sequences at the odd positions
		parts := strings.FieldsFunc(line, func(char rune) bool { return char == '[' || char == ']' })
		supernets, hypernets := []string{}, []string{}
		for i, part := range parts {
			if i%2 == 0 {
				supernets = append(supernets, part)
			} else {
				hypernets = append(hypernets, part)
			}
		}
		if supportsTls(supernets, hypernets) {
			part1Res++
		}
		if supportsSsl(supernets, hypernets) {
			part2Res++
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
