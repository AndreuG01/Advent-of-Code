package main

import (
	"container/heap"
	"fmt"
	"os"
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

const hallway = 11

var roomColumns = []int{2, 4, 6, 8}
var stepEnergy = []int{1, 10, 100, 1000}

type state struct {
	energy int
	burrow string
}

type energyQueue []state

func (queue energyQueue) Len() int           { return len(queue) }
func (queue energyQueue) Less(i, j int) bool { return queue[i].energy < queue[j].energy }
func (queue energyQueue) Swap(i, j int)      { queue[i], queue[j] = queue[j], queue[i] }
func (queue *energyQueue) Push(value any)    { *queue = append(*queue, value.(state)) }
func (queue *energyQueue) Pop() any {
	old := *queue
	last := old[len(old)-1]
	*queue = old[:len(old)-1]
	return last
}

func abs(value int) int {
	if value < 0 {
		return -value
	}
	return value
}

func hallwayClear(burrow string, start int, end int) bool {
	// start itself is not checked, as the amphipod moving can be there
	step := 1
	if start > end {
		step = -1
	}
	for i := start + step; i != end+step; i += step {
		if burrow[i] != '.' {
			return false
		}
	}
	return true
}

func swap(burrow string, first int, second int) string {
	chars := []byte(burrow)
	chars[first], chars[second] = chars[second], chars[first]
	return string(chars)
}

func isRoomColumn(position int) bool {
	for _, column := range roomColumns {
		if column == position {
			return true
		}
	}
	return false
}

func nextMoves(burrow string, energy int, depth int) []state {
	// The burrow is the 11 hallway positions and then each room from top to bottom
	moves := []state{}

	// From the hallway into its room, only if the room has no strangers
	for position := 0; position < hallway; position++ {
		amphipod := burrow[position]
		if amphipod == '.' {
			continue
		}
		room := int(amphipod - 'A')
		roomStart := hallway + room*depth
		roomContent := burrow[roomStart : roomStart+depth]
		strangers := strings.ReplaceAll(strings.ReplaceAll(roomContent, ".", ""), string(amphipod), "")
		if strangers != "" {
			continue
		}
		if !hallwayClear(burrow, position, roomColumns[room]) {
			continue
		}
		spot := strings.LastIndex(roomContent, ".")
		steps := abs(position-roomColumns[room]) + spot + 1
		moves = append(moves, state{energy + steps*stepEnergy[room], swap(burrow, position, roomStart+spot)})
	}

	// From the top of a room to the hallway, unless everybody there is already home
	for room := 0; room < 4; room++ {
		roomStart := hallway + room*depth
		roomContent := burrow[roomStart : roomStart+depth]
		occupants := strings.ReplaceAll(roomContent, ".", "")
		if strings.ReplaceAll(occupants, string(rune('A'+room)), "") == "" {
			continue
		}
		top := depth - len(occupants)
		amphipod := roomContent[top]
		for position := 0; position < hallway; position++ {
			if isRoomColumn(position) {
				continue
			}
			if burrow[roomColumns[room]] != '.' || !hallwayClear(burrow, roomColumns[room], position) {
				continue
			}
			steps := abs(position-roomColumns[room]) + top + 1
			moves = append(moves, state{energy + steps*stepEnergy[amphipod-'A'], swap(burrow, roomStart+top, position)})
		}
	}

	return moves
}

func leastEnergy(rows []string) int {
	// Dijkstra: always continue from the burrow that has spent the least energy so far
	depth := len(rows)
	start := strings.Repeat(".", hallway)
	goal := strings.Repeat(".", hallway)
	for room := 0; room < 4; room++ {
		for _, row := range rows {
			start += string(row[3+2*room])
		}
		goal += strings.Repeat(string(rune('A'+room)), depth)
	}

	bestEnergy := map[string]int{start: 0}
	queue := &energyQueue{{0, start}}
	for queue.Len() > 0 {
		current := heap.Pop(queue).(state)
		if current.burrow == goal {
			return current.energy
		}
		if current.energy > bestEnergy[current.burrow] {
			continue
		}
		for _, next := range nextMoves(current.burrow, current.energy, depth) {
			known, found := bestEnergy[next.burrow]
			if !found || next.energy < known {
				bestEnergy[next.burrow] = next.energy
				heap.Push(queue, next)
			}
		}
	}
	return -1
}

func main() {
	fileContent := readLines(os.Args[1])

	rows := []string{}
	for _, line := range fileContent {
		if strings.Count(line, "A")+strings.Count(line, "B")+strings.Count(line, "C")+strings.Count(line, "D") == 4 {
			rows = append(rows, line)
		}
	}

	part1Res := leastEnergy(rows)
	// The two folded lines of the diagram go between the two rows of the input
	part2Res := leastEnergy([]string{rows[0], "  #D#C#B#A#", "  #D#B#A#C#", rows[1]})

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
