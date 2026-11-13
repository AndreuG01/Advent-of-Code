package main

import (
	"fmt"
	"math"
	"os"
	"strconv"
	"strings"
)

type Item struct{ cost, damage, armor int }

func playerWins(playerHp, playerDamage, playerArmor, bossHp, bossDamage, bossArmor int) bool {
	for {
		bossHp -= max(1, playerDamage-bossArmor)
		if bossHp <= 0 {
			return true
		}
		playerHp -= max(1, bossDamage-playerArmor)
		if playerHp <= 0 {
			return false
		}
	}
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
	bossHp, bossDamage, bossArmor := stats[0], stats[1], stats[2]

	weapons := []Item{{8, 4, 0}, {10, 5, 0}, {25, 6, 0}, {40, 7, 0}, {74, 8, 0}}
	armors := []Item{{0, 0, 0}, {13, 0, 1}, {31, 0, 2}, {53, 0, 3}, {75, 0, 4}, {102, 0, 5}}
	rings := []Item{{25, 1, 0}, {50, 2, 0}, {100, 3, 0}, {20, 0, 1}, {40, 0, 2}, {80, 0, 3}}

	// Exactly 1 weapon, 0 or 1 armor, 0 to 2 rings
	ringOptions := []Item{{0, 0, 0}}
	for i, ring := range rings {
		ringOptions = append(ringOptions, ring)
		for _, other := range rings[i+1:] {
			ringOptions = append(ringOptions, Item{ring.cost + other.cost, ring.damage + other.damage, ring.armor + other.armor})
		}
	}

	part1Res := math.MaxInt
	part2Res := 0
	for _, weapon := range weapons {
		for _, armorItem := range armors {
			for _, ring := range ringOptions {
				cost := weapon.cost + armorItem.cost + ring.cost
				damage := weapon.damage + armorItem.damage + ring.damage
				armor := weapon.armor + armorItem.armor + ring.armor
				if playerWins(100, damage, armor, bossHp, bossDamage, bossArmor) {
					part1Res = min(part1Res, cost)
				} else {
					part2Res = max(part2Res, cost)
				}
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
