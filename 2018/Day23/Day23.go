package main

import (
	"container/heap"
	"fmt"
	"os"
	"regexp"
	"slices"
	"strconv"
	"strings"
)

var bots [][4]int

func abs(value int) int {
	if value < 0 {
		return -value
	}
	return value
}

// Distance from a value to the range [low, low + size - 1]
func axisDistance(value int, low int, size int) int {
	if value < low {
		return low - value
	}
	if value > low+size-1 {
		return value - (low + size - 1)
	}
	return 0
}

// Bots that reach at least one point of the cube
func botsInRange(x int, y int, z int, size int) int {
	count := 0
	for _, bot := range bots {
		if axisDistance(bot[0], x, size)+axisDistance(bot[1], y, size)+axisDistance(bot[2], z, size) <= bot[3] {
			count++
		}
	}
	return count
}

func originDistance(x int, y int, z int, size int) int {
	return axisDistance(0, x, size) + axisDistance(0, y, size) + axisDistance(0, z, size)
}

// (minus the bots in range, distance to the origin, size, x, y, z)
type Queue [][6]int

func (q Queue) Len() int           { return len(q) }
func (q Queue) Less(i, j int) bool { return slices.Compare(q[i][:], q[j][:]) < 0 }
func (q Queue) Swap(i, j int)      { q[i], q[j] = q[j], q[i] }
func (q *Queue) Push(item any)     { *q = append(*q, item.([6]int)) }
func (q *Queue) Pop() any {
	old := *q
	item := old[len(old)-1]
	*q = old[:len(old)-1]
	return item
}

func cube(x int, y int, z int, size int) [6]int {
	return [6]int{-botsInRange(x, y, z, size), originDistance(x, y, z, size), size, x, y, z}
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

	// e.g. "pos=<0,0,0>, r=4" -> [0, 0, 0, 4]
	number := regexp.MustCompile(`-?\d+`)
	for _, line := range strings.Split(fileContent, "\n") {
		var bot [4]int
		for i, text := range number.FindAllString(line, -1) {
			bot[i], _ = strconv.Atoi(text)
		}
		bots = append(bots, bot)
	}

	strongest := bots[0]
	for _, bot := range bots {
		if bot[3] > strongest[3] {
			strongest = bot
		}
	}
	for _, bot := range bots {
		if abs(bot[0]-strongest[0])+abs(bot[1]-strongest[1])+abs(bot[2]-strongest[2]) <= strongest[3] {
			part1Res++
		}
	}

	// A cube big enough for everything, split in 8 again and again. The queue
	// always takes the cube that could hold the most bots, so the first single
	// point to come out is the best one
	largest := 0
	for _, bot := range bots {
		for _, value := range bot {
			largest = max(largest, abs(value))
		}
	}
	size := 1
	for size <= largest {
		size *= 2
	}
	corner := -size
	size *= 2

	queue := &Queue{cube(corner, corner, corner, size)}
	for queue.Len() > 0 {
		item := heap.Pop(queue).([6]int)
		distance, size, x, y, z := item[1], item[2], item[3], item[4], item[5]
		if size == 1 {
			part2Res = distance
			break
		}

		half := size / 2
		for _, dx := range []int{0, half} {
			for _, dy := range []int{0, half} {
				for _, dz := range []int{0, half} {
					heap.Push(queue, cube(x+dx, y+dy, z+dz, half))
				}
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
