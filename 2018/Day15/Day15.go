package main

import (
	"fmt"
	"os"
	"sort"
	"strings"
)

var lines []string
var width int

// A position is row * width + column, so comparing them is comparing in reading order
func neighbours(pos int) [4]int {
	return [4]int{pos - width, pos - 1, pos + 1, pos + width} // also in reading order
}

func isAdjacent(a int, b int) bool {
	for _, pos := range neighbours(a) {
		if pos == b {
			return true
		}
	}
	return false
}

type Unit struct {
	kind   byte
	pos    int
	attack int
	hp     int
}

// -1 marks the positions that can't be reached
func distancesFrom(start int, walls []bool, occupied []bool) []int {
	distances := make([]int, len(walls))
	for i := range distances {
		distances[i] = -1
	}
	distances[start] = 0
	queue := []int{start}
	for len(queue) > 0 {
		curr := queue[0]
		queue = queue[1:]
		for _, pos := range neighbours(curr) {
			if !walls[pos] && !occupied[pos] && distances[pos] < 0 {
				distances[pos] = distances[curr] + 1
				queue = append(queue, pos)
			}
		}
	}
	return distances
}

func move(unit *Unit, enemies []*Unit, walls []bool, occupied []bool) {
	for _, enemy := range enemies {
		if isAdjacent(unit.pos, enemy.pos) {
			return
		}
	}

	distances := distancesFrom(unit.pos, walls, occupied)

	// Nearest square, the first in reading order if tied
	chosen := -1
	for _, enemy := range enemies {
		for _, pos := range neighbours(enemy.pos) {
			if walls[pos] || occupied[pos] || distances[pos] < 0 {
				continue
			}
			if chosen < 0 || distances[pos] < distances[chosen] || (distances[pos] == distances[chosen] && pos < chosen) {
				chosen = pos
			}
		}
	}
	if chosen < 0 {
		return
	}

	// The first step in reading order among those on a shortest path
	back := distancesFrom(chosen, walls, occupied)
	step := -1
	for _, pos := range neighbours(unit.pos) {
		if back[pos] < 0 {
			continue
		}
		if step < 0 || back[pos] < back[step] || (back[pos] == back[step] && pos < step) {
			step = pos
		}
	}

	occupied[unit.pos] = false
	occupied[step] = true
	unit.pos = step
}

// Returns (outcome, whether any elf died)
func battle(elfAttack int) (int, bool) {
	walls := make([]bool, len(lines)*width)
	units := []*Unit{}
	for r, line := range lines {
		for c := 0; c < len(line); c++ {
			pos := r*width + c
			switch line[c] {
			case '#':
				walls[pos] = true
			case 'E':
				units = append(units, &Unit{'E', pos, elfAttack, 200})
			case 'G':
				units = append(units, &Unit{'G', pos, 3, 200})
			}
		}
	}
	numElves := 0
	for _, unit := range units {
		if unit.kind == 'E' {
			numElves++
		}
	}

	rounds := 0
	for {
		sort.Slice(units, func(i, j int) bool { return units[i].pos < units[j].pos })
		occupied := make([]bool, len(walls))
		for _, unit := range units {
			occupied[unit.pos] = true
		}

		for _, unit := range units {
			if unit.hp <= 0 {
				continue
			}

			enemies := []*Unit{}
			for _, other := range units {
				if other.kind != unit.kind && other.hp > 0 {
					enemies = append(enemies, other)
				}
			}
			if len(enemies) == 0 {
				totalHp := 0
				elvesAlive := 0
				for _, other := range units {
					if other.hp > 0 {
						totalHp += other.hp
						if other.kind == 'E' {
							elvesAlive++
						}
					}
				}
				return rounds * totalHp, elvesAlive < numElves
			}

			move(unit, enemies, walls, occupied)

			var target *Unit
			for _, enemy := range enemies {
				if !isAdjacent(unit.pos, enemy.pos) {
					continue
				}
				if target == nil || enemy.hp < target.hp || (enemy.hp == target.hp && enemy.pos < target.pos) {
					target = enemy
				}
			}
			if target != nil {
				target.hp -= unit.attack
				if target.hp <= 0 {
					occupied[target.pos] = false
				}
			}
		}

		alive := []*Unit{}
		for _, unit := range units {
			if unit.hp > 0 {
				alive = append(alive, unit)
			}
		}
		units = alive
		rounds++
	}
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part2Res := 0

	lines = strings.Split(fileContent, "\n")
	width = len(lines[0])

	part1Res, _ := battle(3)

	// The lowest attack power that lets the elves win without losses
	elfAttack := 4
	for {
		outcome, elfDied := battle(elfAttack)
		if !elfDied {
			part2Res = outcome
			break
		}
		elfAttack++
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
