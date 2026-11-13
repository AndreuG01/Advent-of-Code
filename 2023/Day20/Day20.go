package main

import (
	"fmt"
	"os"
	"strings"
)

type Pulse struct {
	source, name string
	high         bool
}

type Machine struct {
	types        map[string]byte // name -> '%', '&' or 'b'
	destinations map[string][]string
	flipFlops    map[string]bool
	memory       map[string]map[string]bool
	feeder       string
	firstHigh    map[string]int // input of the feeder -> first button press in which it sends a high pulse
}

func gcd(a, b int) int {
	if b == 0 {
		return a
	}
	return gcd(b, a%b)
}

// Returns the number of low and high pulses sent
func (machine *Machine) pushButton(press int) (int, int) {
	low, high := 0, 0
	queue := []Pulse{{"button", "broadcaster", false}}
	for len(queue) > 0 {
		pulse := queue[0]
		queue = queue[1:]
		if pulse.high {
			high++
			if pulse.name == machine.feeder {
				if _, seen := machine.firstHigh[pulse.source]; !seen {
					machine.firstHigh[pulse.source] = press
				}
			}
		} else {
			low++
		}

		moduleType, exists := machine.types[pulse.name]
		if !exists {
			continue // An untyped module, like output
		}

		newPulse := pulse.high
		if moduleType == '%' {
			if pulse.high {
				continue
			}
			machine.flipFlops[pulse.name] = !machine.flipFlops[pulse.name]
			newPulse = machine.flipFlops[pulse.name]
		} else if moduleType == '&' {
			inputs := machine.memory[pulse.name]
			inputs[pulse.source] = pulse.high
			newPulse = false
			for _, value := range inputs {
				newPulse = newPulse || !value
			}
		}

		for _, target := range machine.destinations[pulse.name] {
			queue = append(queue, Pulse{pulse.name, target, newPulse})
		}
	}
	return low, high
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	lines := strings.Split(strings.TrimSpace(string(data)), "\n")

	machine := Machine{
		types:        map[string]byte{},
		destinations: map[string][]string{},
		flipFlops:    map[string]bool{},
		memory:       map[string]map[string]bool{},
		firstHigh:    map[string]int{},
	}

	for _, line := range lines {
		name, targets, _ := strings.Cut(line, " -> ")
		if name == "broadcaster" {
			machine.types[name] = 'b'
		} else {
			moduleType := name[0]
			name = name[1:]
			machine.types[name] = moduleType
			if moduleType == '%' {
				machine.flipFlops[name] = false
			} else {
				machine.memory[name] = map[string]bool{}
			}
		}
		machine.destinations[name] = strings.Split(targets, ", ")
	}

	for name, targets := range machine.destinations {
		for _, target := range targets {
			if inputs, exists := machine.memory[target]; exists {
				inputs[name] = false
			}
			if target == "rx" {
				machine.feeder = name
			}
		}
	}

	totalLow, totalHigh := 0, 0
	for press := 1; press <= 1000; press++ {
		low, high := machine.pushButton(press)
		totalLow += low
		totalHigh += high
	}
	part1Res := totalLow * totalHigh

	// The examples have no rx module
	part2Res := 0
	if machine.feeder != "" {
		press := 1000
		for len(machine.firstHigh) < len(machine.memory[machine.feeder]) {
			press++
			machine.pushButton(press)
		}
		part2Res = 1
		for _, value := range machine.firstHigh {
			part2Res = part2Res / gcd(part2Res, value) * value
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}
