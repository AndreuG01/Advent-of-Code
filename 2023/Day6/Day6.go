package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func computeCombinations(time, distance int) int {
	res := 0
	for j := 0; j <= time; j++ {
		if j*(time-j) > distance {
			res++
		}
	}
	return res
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	lines := strings.Split(strings.TrimSpace(string(data)), "\n")
	times := strings.Fields(lines[0])[1:]
	distances := strings.Fields(lines[1])[1:]

	part1Res := 1
	for i := range times {
		time, _ := strconv.Atoi(times[i])
		distance, _ := strconv.Atoi(distances[i])
		part1Res *= computeCombinations(time, distance)
	}

	timePart2, _ := strconv.Atoi(strings.Join(times, ""))
	distancePart2, _ := strconv.Atoi(strings.Join(distances, ""))
	part2Res := computeCombinations(timePart2, distancePart2)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
