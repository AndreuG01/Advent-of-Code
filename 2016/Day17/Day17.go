package main

import (
	"crypto/md5"
	"encoding/hex"
	"fmt"
	"os"
	"strings"
)

type position struct {
	x, y int
	path string
}

type move struct {
	name   string
	dx, dy int
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := ""
	part2Res := 0

	moves := []move{{"U", 0, -1}, {"D", 0, 1}, {"L", -1, 0}, {"R", 1, 0}}

	// Breadth first: the first path to arrive is the shortest one, and every path
	// has to be followed to its end to find the longest
	queue := []position{{0, 0, ""}}
	for len(queue) > 0 {
		current := queue[0]
		queue = queue[1:]
		if current.x == 3 && current.y == 3 {
			if part1Res == "" {
				part1Res = current.path
			}
			part2Res = len(current.path) // paths come out from shorter to longer
			continue                     // the path ends as soon as it reaches the vault
		}

		sum := md5.Sum([]byte(fileContent + current.path))
		digest := hex.EncodeToString(sum[:])
		for i, next := range moves {
			newX, newY := current.x+next.dx, current.y+next.dy
			if newX >= 0 && newX < 4 && newY >= 0 && newY < 4 && strings.IndexByte("bcdef", digest[i]) >= 0 {
				queue = append(queue, position{newX, newY, current.path + next.name})
			}
		}
	}

	fmt.Printf("Part 1 res: %s\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
