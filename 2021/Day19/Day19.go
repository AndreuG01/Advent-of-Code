package main

import (
	"fmt"
	"os"
	"strconv"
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

type point [3]int

func readScanners(fileContent []string) [][]point {
	scanners := [][]point{}
	for _, line := range fileContent {
		if strings.HasPrefix(line, "---") {
			scanners = append(scanners, []point{})
		} else if line != "" {
			beacon := point{}
			for i, field := range strings.Split(line, ",") {
				beacon[i], _ = strconv.Atoi(field)
			}
			scanners[len(scanners)-1] = append(scanners[len(scanners)-1], beacon)
		}
	}
	return scanners
}

func allRotations() [][6]int {
	// The 24 rotations: (axis for x, axis for y, axis for z, sign for x, sign for y, sign for z)
	rotations := [][6]int{}
	orders := [][3]int{{0, 1, 2}, {1, 2, 0}, {2, 0, 1}, {0, 2, 1}, {2, 1, 0}, {1, 0, 2}}
	signs := []int{1, -1}
	for i, order := range orders {
		orderSign := 1 // the last 3 orders swap two axes, which mirrors the space
		if i >= 3 {
			orderSign = -1
		}
		for _, signX := range signs {
			for _, signY := range signs {
				for _, signZ := range signs {
					if orderSign*signX*signY*signZ == 1 { // skip the mirrored ones
						rotations = append(rotations, [6]int{order[0], order[1], order[2], signX, signY, signZ})
					}
				}
			}
		}
	}
	return rotations
}

func rotate(beacons []point, rotation [6]int) []point {
	rotated := make([]point, len(beacons))
	for i, beacon := range beacons {
		rotated[i] = point{beacon[rotation[0]] * rotation[3], beacon[rotation[1]] * rotation[4], beacon[rotation[2]] * rotation[5]}
	}
	return rotated
}

func findOffset(known []point, rotated []point) (point, bool) {
	// If 12 beacons match, returns the position of the second scanner seen from the first one
	offsets := map[point]int{}
	for _, first := range known {
		for _, second := range rotated {
			offset := point{first[0] - second[0], first[1] - second[1], first[2] - second[2]}
			offsets[offset]++
			if offsets[offset] >= 12 {
				return offset, true
			}
		}
	}
	return point{}, false
}

func abs(value int) int {
	if value < 0 {
		return -value
	}
	return value
}

func main() {
	fileContent := readLines(os.Args[1])

	scanners := readScanners(fileContent)
	rotations := allRotations()

	// Put every scanner in the coordinates of scanner 0
	positions := []point{{0, 0, 0}}
	aligned := [][]point{scanners[0]}
	pending := scanners[1:]

	for current := 0; current < len(aligned); current++ {
		remaining := [][]point{}
		for _, scanner := range pending {
			found := false
			for _, rotation := range rotations {
				rotated := rotate(scanner, rotation)
				offset, matched := findOffset(aligned[current], rotated)
				if matched {
					moved := make([]point, len(rotated))
					for i, beacon := range rotated {
						moved[i] = point{beacon[0] + offset[0], beacon[1] + offset[1], beacon[2] + offset[2]}
					}
					aligned = append(aligned, moved)
					positions = append(positions, offset)
					found = true
					break
				}
			}
			if !found {
				remaining = append(remaining, scanner)
			}
		}
		pending = remaining
	}

	beacons := map[point]bool{}
	for _, scanner := range aligned {
		for _, beacon := range scanner {
			beacons[beacon] = true
		}
	}

	part1Res := len(beacons)
	part2Res := 0
	for _, first := range positions {
		for _, second := range positions {
			part2Res = max(part2Res, abs(first[0]-second[0])+abs(first[1]-second[1])+abs(first[2]-second[2]))
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
