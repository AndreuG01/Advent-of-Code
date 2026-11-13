package main

import (
	"fmt"
	"os"
	"sort"
	"strings"
)

var grid []string

type Cart struct {
	x, y, dx, dy int
	turns        int
	crashed      bool
}

func (cart *Cart) move() {
	cart.x += cart.dx
	cart.y += cart.dy
	track := grid[cart.y][cart.x]
	if track == '/' {
		cart.dx, cart.dy = -cart.dy, -cart.dx
	} else if track == '\\' {
		cart.dx, cart.dy = cart.dy, cart.dx
	} else if track == '+' {
		// Left, straight, right, and again
		if cart.turns%3 == 0 {
			cart.dx, cart.dy = cart.dy, -cart.dx
		} else if cart.turns%3 == 2 {
			cart.dx, cart.dy = -cart.dy, cart.dx
		}
		cart.turns++
	}
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	// Not stripped: the spaces at the start of the lines are part of the map
	fileContent := strings.TrimRight(string(data), "\n")

	grid = strings.Split(fileContent, "\n")

	directions := map[byte][2]int{'^': {0, -1}, '>': {1, 0}, 'v': {0, 1}, '<': {-1, 0}}

	carts := []*Cart{}
	for y, row := range grid {
		for x := 0; x < len(row); x++ {
			if direction, isCart := directions[row[x]]; isCart {
				carts = append(carts, &Cart{x: x, y: y, dx: direction[0], dy: direction[1]})
			}
		}
	}

	firstCrash := ""
	for len(carts) > 1 {
		// Carts move in reading order
		sort.SliceStable(carts, func(i, j int) bool {
			if carts[i].y != carts[j].y {
				return carts[i].y < carts[j].y
			}
			return carts[i].x < carts[j].x
		})
		for _, cart := range carts {
			if cart.crashed {
				continue
			}
			cart.move()
			for _, other := range carts {
				if other != cart && !other.crashed && other.x == cart.x && other.y == cart.y {
					cart.crashed = true
					other.crashed = true
					if firstCrash == "" {
						firstCrash = fmt.Sprintf("%d,%d", cart.x, cart.y)
					}
				}
			}
		}

		remaining := []*Cart{}
		for _, cart := range carts {
			if !cart.crashed {
				remaining = append(remaining, cart)
			}
		}
		carts = remaining
	}

	part1Res := firstCrash
	part2Res := fmt.Sprintf("%d,%d", carts[0].x, carts[0].y)

	fmt.Printf("Part 1 res: %s\n", part1Res)
	fmt.Printf("Part 2 res: %s\n", part2Res)
}
