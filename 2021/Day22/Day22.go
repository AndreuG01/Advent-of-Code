package main

import (
	"fmt"
	"os"
	"regexp"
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

// x1, x2, y1, y2, z1, z2, sign
type cuboid [7]int

func overlap(first cuboid, other cuboid) (cuboid, bool) {
	// The overlap with other, with the opposite sign of first, if they touch
	x1, x2 := max(first[0], other[0]), min(first[1], other[1])
	y1, y2 := max(first[2], other[2]), min(first[3], other[3])
	z1, z2 := max(first[4], other[4]), min(first[5], other[5])
	if x1 > x2 || y1 > y2 || z1 > z2 {
		return cuboid{}, false
	}
	return cuboid{x1, x2, y1, y2, z1, z2, -first[6]}, true
}

func volume(shape cuboid) int {
	return shape[6] * (shape[1] - shape[0] + 1) * (shape[3] - shape[2] + 1) * (shape[5] - shape[4] + 1)
}

func reboot(fileContent []string, onlySmall bool) int {
	// Every step cancels what it overlaps by adding the overlap with the opposite sign.
	// The cubes that are on is then the sum of all the signed volumes.
	numberPattern := regexp.MustCompile(`-?\d+`)
	cuboids := []cuboid{}
	for _, line := range fileContent {
		step := cuboid{6: 1}
		small := true
		for i, field := range numberPattern.FindAllString(line, -1) {
			step[i], _ = strconv.Atoi(field)
			small = small && step[i] >= -50 && step[i] <= 50
		}
		if onlySmall && !small {
			continue
		}

		added := []cuboid{}
		for _, shape := range cuboids {
			if common, touches := overlap(shape, step); touches {
				added = append(added, common)
			}
		}
		if strings.HasPrefix(line, "on") {
			added = append(added, step)
		}
		cuboids = append(cuboids, added...)
	}

	total := 0
	for _, shape := range cuboids {
		total += volume(shape)
	}
	return total
}

func main() {
	fileContent := readLines(os.Args[1])

	part1Res := reboot(fileContent, true)
	part2Res := reboot(fileContent, false)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
