package main

import (
	"fmt"
	"os"
	"strings"
)

const minutes = 1000000000

var height, width int

func nextMinute(area []string) []string {
	newArea := []string{}
	for y := 0; y < height; y++ {
		row := []byte{}
		for x := 0; x < width; x++ {
			trees := 0
			yards := 0
			for j := max(y-1, 0); j < min(y+2, height); j++ {
				for i := max(x-1, 0); i < min(x+2, width); i++ {
					if i == x && j == y {
						continue
					}
					if area[j][i] == '|' {
						trees++
					} else if area[j][i] == '#' {
						yards++
					}
				}
			}
			acre := area[y][x]
			if acre == '.' && trees >= 3 {
				acre = '|'
			} else if acre == '|' && yards >= 3 {
				acre = '#'
			} else if acre == '#' && !(yards >= 1 && trees >= 1) {
				acre = '.'
			}
			row = append(row, acre)
		}
		newArea = append(newArea, string(row))
	}
	return newArea
}

func resourceValue(area []string) int {
	text := strings.Join(area, "")
	return strings.Count(text, "|") * strings.Count(text, "#")
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	area := strings.Split(fileContent, "\n")
	height = len(area)
	width = len(area[0])

	// The area ends up repeating, so the far future is somewhere in the loop
	seen := map[string]int{}
	history := [][]string{}
	minute := 0
	for {
		key := strings.Join(area, "\n")
		if _, repeated := seen[key]; repeated {
			break
		}
		seen[key] = minute
		history = append(history, area)
		area = nextMinute(area)
		minute++
	}

	loopStart := seen[strings.Join(area, "\n")]
	loopLength := minute - loopStart

	part1Res := resourceValue(history[10])
	part2Res := resourceValue(history[loopStart+(minutes-loopStart)%loopLength])

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
