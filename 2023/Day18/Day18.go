package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

type Step struct {
	direction byte
	meters    int
}

// Shoelace formula for the area inside the path, and Pick's theorem to add the
// outer half of the trench
func lagoonSize(plan []Step) int {
	row, col, area, perimeter := 0, 0, 0, 0
	for _, step := range plan {
		rowDir, colDir := -1, 0
		switch step.direction {
		case 'R':
			rowDir, colDir = 0, 1
		case 'D':
			rowDir, colDir = 1, 0
		case 'L':
			rowDir, colDir = 0, -1
		}
		newRow := row + rowDir*step.meters
		newCol := col + colDir*step.meters
		area += row*newCol - newRow*col
		perimeter += step.meters
		row = newRow
		col = newCol
	}
	if area < 0 {
		area = -area
	}
	return area/2 + perimeter/2 + 1
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	lines := strings.Split(strings.TrimSpace(string(data)), "\n")

	plan := []Step{}
	hexPlan := []Step{}
	for _, line := range lines {
		words := strings.Fields(line)
		meters, _ := strconv.Atoi(words[1])
		plan = append(plan, Step{words[0][0], meters})

		// Part 2: (#70c710) means 0x70c71 meters in direction 0
		color := words[2]
		hexMeters, _ := strconv.ParseInt(color[2:7], 16, 64)
		hexPlan = append(hexPlan, Step{"RDLU"[color[7]-'0'], int(hexMeters)})
	}

	fmt.Printf("Part 1 res: %d\n", lagoonSize(plan))
	fmt.Printf("Part 2 res: %d\n", lagoonSize(hexPlan))
}
