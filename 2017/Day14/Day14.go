package main

import (
	"fmt"
	"os"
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

// The 16 dense numbers of the hash
func knotHash(text string) [16]int {
	lengths := []int{}
	for i := 0; i < len(text); i++ {
		lengths = append(lengths, int(text[i]))
	}
	lengths = append(lengths, 17, 31, 73, 47, 23)
	marks := [256]int{}
	for i := range marks {
		marks[i] = i
	}
	position := 0
	skip := 0
	for round := 0; round < 64; round++ {
		for _, length := range lengths {
			for i := 0; i < length/2; i++ {
				a := (position + i) % 256
				b := (position + length - 1 - i) % 256
				marks[a], marks[b] = marks[b], marks[a]
			}
			position = (position + length + skip) % 256
			skip++
		}
	}

	dense := [16]int{}
	for i := range marks {
		dense[i/16] ^= marks[i]
	}
	return dense
}

func main() {
	fileContent := readInput()

	part1Res := 0
	part2Res := 0

	rows := [128][128]bool{}
	for row := 0; row < 128; row++ {
		dense := knotHash(fmt.Sprintf("%s-%d", fileContent, row))
		for col := 0; col < 128; col++ {
			rows[row][col] = dense[col/8]>>(7-col%8)&1 == 1
			if rows[row][col] {
				part1Res++
			}
		}
	}

	// Every used square that is still unseen starts a new region
	seen := [128][128]bool{}
	for row := 0; row < 128; row++ {
		for col := 0; col < 128; col++ {
			if !rows[row][col] || seen[row][col] {
				continue
			}
			part2Res++
			seen[row][col] = true
			pending := [][2]int{{row, col}}
			for len(pending) > 0 {
				r, c := pending[len(pending)-1][0], pending[len(pending)-1][1]
				pending = pending[:len(pending)-1]
				for _, next := range [][2]int{{r + 1, c}, {r - 1, c}, {r, c + 1}, {r, c - 1}} {
					nextR, nextC := next[0], next[1]
					if nextR >= 0 && nextR < 128 && nextC >= 0 && nextC < 128 {
						if rows[nextR][nextC] && !seen[nextR][nextC] {
							seen[nextR][nextC] = true
							pending = append(pending, next)
						}
					}
				}
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
