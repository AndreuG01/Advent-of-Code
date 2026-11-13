package main

import (
	"fmt"
	"os"
	"sort"
	"strconv"
	"strings"
)

type Column struct {
	x, y int
}

type Height struct {
	height, brick int
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	lines := strings.Split(strings.TrimSpace(string(data)), "\n")

	bricks := [][]int{}
	for _, line := range lines {
		brick := []int{}
		for _, text := range strings.FieldsFunc(line, func(c rune) bool { return c == ',' || c == '~' }) {
			num, _ := strconv.Atoi(text)
			brick = append(brick, num)
		}
		bricks = append(bricks, brick)
	}

	// Lowest bricks first, so each one falls onto bricks that have already settled
	sort.SliceStable(bricks, func(a, b int) bool {
		return min(bricks[a][2], bricks[a][5]) < min(bricks[b][2], bricks[b][5])
	})

	heights := map[Column]Height{}                // (x, y) -> height of the highest cube, brick it belongs to
	supportedBy := make([]map[int]bool, len(bricks)) // supportedBy[i] = bricks that hold brick i
	supports := make([][]int, len(bricks))           // supports[i] = bricks that brick i holds

	for i, brick := range bricks {
		x1, y1, z1, x2, y2, z2 := brick[0], brick[1], brick[2], brick[3], brick[4], brick[5]
		columns := []Column{}
		for x := min(x1, x2); x <= max(x1, x2); x++ {
			for y := min(y1, y2); y <= max(y1, y2); y++ {
				columns = append(columns, Column{x, y})
			}
		}

		floor := 0
		for _, column := range columns {
			floor = max(floor, heights[column].height)
		}

		supportedBy[i] = map[int]bool{}
		for _, column := range columns {
			if entry, exists := heights[column]; exists && entry.height == floor {
				supportedBy[i][entry.brick] = true
			}
		}
		for below := range supportedBy[i] {
			supports[below] = append(supports[below], i)
		}

		top := floor + max(z1-z2, z2-z1) + 1
		for _, column := range columns {
			heights[column] = Height{top, i}
		}
	}

	// A brick is safe if everything it holds has another support
	part1Res := 0
	for _, held := range supports {
		safe := true
		for _, brick := range held {
			safe = safe && len(supportedBy[brick]) > 1
		}
		if safe {
			part1Res++
		}
	}

	// Part 2: bricks are in falling order, so one pass finds everything that falls
	part2Res := 0
	for i := range bricks {
		fallen := make([]bool, len(bricks))
		fallen[i] = true
		for j := i + 1; j < len(bricks); j++ {
			falls := len(supportedBy[j]) > 0
			for brick := range supportedBy[j] {
				falls = falls && fallen[brick]
			}
			if falls {
				fallen[j] = true
				part2Res++
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
