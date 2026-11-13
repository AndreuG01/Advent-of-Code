package main

import (
	"container/heap"
	"fmt"
	"os"
	"strconv"
	"strings"
)

type State struct{ spent, hp, mana, boss, shield, poison, recharge int }

type Queue []State

func (q Queue) Len() int           { return len(q) }
func (q Queue) Less(i, j int) bool { return q[i].spent < q[j].spent }
func (q Queue) Swap(i, j int)      { q[i], q[j] = q[j], q[i] }
func (q *Queue) Push(x any)        { *q = append(*q, x.(State)) }
func (q *Queue) Pop() any {
	old := *q
	last := old[len(old)-1]
	*q = old[:len(old)-1]
	return last
}

func applyEffects(state *State) int {
	armor := 0
	if state.shield > 0 {
		armor = 7
	}
	if state.poison > 0 {
		state.boss -= 3
	}
	if state.recharge > 0 {
		state.mana += 101
	}
	state.shield = max(state.shield-1, 0)
	state.poison = max(state.poison-1, 0)
	state.recharge = max(state.recharge-1, 0)
	return armor
}

// Every spell that can be cast now, as the state right after casting it
func castSpells(state State) []State {
	missile := state // Magic Missile
	missile.spent, missile.mana, missile.boss = state.spent+53, state.mana-53, state.boss-4
	drain := state // Drain
	drain.spent, drain.mana, drain.hp, drain.boss = state.spent+73, state.mana-73, state.hp+2, state.boss-2
	options := []State{missile, drain}
	if state.shield == 0 {
		shield := state
		shield.spent, shield.mana, shield.shield = state.spent+113, state.mana-113, 6
		options = append(options, shield)
	}
	if state.poison == 0 {
		poison := state
		poison.spent, poison.mana, poison.poison = state.spent+173, state.mana-173, 6
		options = append(options, poison)
	}
	if state.recharge == 0 {
		recharge := state
		recharge.spent, recharge.mana, recharge.recharge = state.spent+229, state.mana-229, 5
		options = append(options, recharge)
	}
	affordable := []State{}
	for _, option := range options {
		if option.mana >= 0 {
			affordable = append(affordable, option)
		}
	}
	return affordable
}

// Dijkstra: always continue from the fight that has spent the least mana so far,
// so the first won fight taken from the queue is the cheapest one. -1 if it can't be won
func leastMana(playerHp, playerMana, bossHp, bossDamage int, hard bool) int {
	queue := &Queue{{0, playerHp, playerMana, bossHp, 0, 0, 0}}
	seen := map[State]bool{}
	for queue.Len() > 0 {
		state := heap.Pop(queue).(State)
		if state.boss <= 0 {
			return state.spent
		}
		if seen[state] {
			continue
		}
		seen[state] = true

		// Player turn
		if hard {
			// Part 2: lose 1 HP at the start of each player turn, before effects
			state.hp--
			if state.hp <= 0 {
				continue
			}
		}

		applyEffects(&state)
		if state.boss <= 0 {
			heap.Push(queue, state)
			continue
		}

		for _, next := range castSpells(state) {
			// Boss turn
			armor := applyEffects(&next)
			if next.boss > 0 {
				next.hp -= max(1, bossDamage-armor)
				if next.hp <= 0 {
					continue
				}
			}
			heap.Push(queue, next)
		}
	}
	return -1
}

func show(mana int) string {
	if mana == -1 {
		return "None"
	}
	return strconv.Itoa(mana)
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	stats := []int{}
	for _, line := range strings.Split(strings.TrimSpace(string(data)), "\n") {
		value, _ := strconv.Atoi(strings.Split(line, ": ")[1])
		stats = append(stats, value)
	}
	bossHp, bossDamage := stats[0], stats[1]

	// The puzzle's examples use a weaker player
	playerHp, playerMana := 50, 500
	if strings.Contains(os.Args[1], "example") {
		playerHp, playerMana = 10, 250
	}

	fmt.Printf("Part 1 res: %s\n", show(leastMana(playerHp, playerMana, bossHp, bossDamage, false)))
	fmt.Printf("Part 2 res: %s\n", show(leastMana(playerHp, playerMana, bossHp, bossDamage, true)))
}
