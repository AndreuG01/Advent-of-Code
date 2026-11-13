package main

import (
	"fmt"
	"math/rand"
	"os"
	"sort"
	"strconv"
	"strings"
)

func readText(path string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimRight(string(data), " \t\r\n")
}

func readLines(path string) []string {
	return strings.Split(readText(path), "\n")
}

type Gate struct{ a, op, b string }
type Gates map[string]Gate

var wires = map[string]int{}
var gates = Gates{}
var xWires []string
var lastZ string

func operation(op string, a, b int) int {
	switch op {
	case "AND":
		return a & b
	case "OR":
		return a | b
	}
	return a ^ b
}

func value(wire string) int {
	// There are no loops, so a wire's value can be worked out by first working
	// out the inputs of the gate that drives it
	if _, found := wires[wire]; !found {
		gate := gates[wire]
		a, b := value(gate.a), value(gate.b)
		wires[wire] = operation(gate.op, a, b)
	}
	return wires[wire]
}

func isInput(wire string) bool {
	return wire[0] == 'x' || wire[0] == 'y'
}

func firstBit(a, b string) bool {
	return (a == "x00" && b == "y00") || (a == "y00" && b == "x00")
}

func findSuspects() []string {
	// wire -> operations of the gates that read it
	readers := map[string]map[string]bool{}
	for _, gate := range gates {
		for _, wire := range []string{gate.a, gate.b} {
			if readers[wire] == nil {
				readers[wire] = map[string]bool{}
			}
			readers[wire][gate.op] = true
		}
	}

	suspects := map[string]bool{}
	for out, gate := range gates {
		a, op, b := gate.a, gate.op, gate.b
		isZ := out[0] == 'z'
		// Every output bit is an XOR except the last one, which is the final carry
		if isZ && out != lastZ && op != "XOR" {
			suspects[out] = true
		}
		if out == lastZ && op != "OR" {
			suspects[out] = true
		}
		// An XOR of two internal wires can only be the one producing a z bit
		if op == "XOR" && !isInput(a) && !isZ {
			suspects[out] = true
		}
		// The partial sum of x_i and y_i has to go into the XOR of the next level
		if op == "XOR" && isInput(a) && !firstBit(a, b) && !readers[out]["XOR"] {
			suspects[out] = true
		}
		// Both carry halves are only combined by an OR (except bit 0, whose
		// carry goes straight into bit 1)
		if op == "AND" && !firstBit(a, b) && !(len(readers[out]) == 1 && readers[out]["OR"]) {
			suspects[out] = true
		}
	}

	var res []string
	for wire := range suspects {
		res = append(res, wire)
	}
	sort.Strings(res)
	return res
}

func wireName(prefix string, i int) string {
	return fmt.Sprintf("%s%02d", prefix, i)
}

// A bad swap can create a loop, which a correct adder never has: -1 reports it
func evaluate(gates Gates, values map[string]int, wire string, depth int) int {
	if found, ok := values[wire]; ok {
		return found
	}
	if depth > len(gates) {
		return -1
	}
	gate := gates[wire]
	a := evaluate(gates, values, gate.a, depth+1)
	if a < 0 {
		return -1
	}
	b := evaluate(gates, values, gate.b, depth+1)
	if b < 0 {
		return -1
	}
	values[wire] = operation(gate.op, a, b)
	return values[wire]
}

func add(gates Gates, x, y int) int {
	values := map[string]int{}
	for i := range xWires {
		values[wireName("x", i)] = x >> i & 1
		values[wireName("y", i)] = y >> i & 1
	}
	total := 0
	for i := 0; i <= len(xWires); i++ {
		bit := evaluate(gates, values, wireName("z", i), 0)
		if bit < 0 {
			return -1
		}
		total |= bit << i
	}
	return total
}

func addsCorrectly(gates Gates) bool {
	rng := rand.New(rand.NewSource(0))
	limit := 1<<len(xWires) - 1
	tests := [][2]int{{limit, 1}, {limit, limit}, {0, 0}}
	for i := 0; i < 30; i++ {
		tests = append(tests, [2]int{int(rng.Int63()) & limit, int(rng.Int63()) & limit})
	}
	for _, test := range tests {
		if add(gates, test[0], test[1]) != test[0]+test[1] {
			return false
		}
	}
	return true
}

// Tries every way of splitting the wires into pairs, swapping them on top of the circuit
func somePairingWorks(items []string, swapped Gates) bool {
	if len(items) == 0 {
		return addsCorrectly(swapped)
	}
	first := items[0]
	for i := 1; i < len(items); i++ {
		other := items[i]
		var rest []string
		rest = append(rest, items[1:i]...)
		rest = append(rest, items[i+1:]...)
		next := Gates{}
		for wire, gate := range swapped {
			next[wire] = gate
		}
		next[first] = swapped[other]
		next[other] = swapped[first]
		if somePairingWorks(rest, next) {
			return true
		}
	}
	return false
}

func main() {
	fileContent := readLines(os.Args[1])

	readingValues := true
	for _, line := range fileContent {
		if line == "" {
			readingValues = false
		} else if readingValues {
			parts := strings.Fields(line) // "x00: 1"
			wires[strings.TrimSuffix(parts[0], ":")], _ = strconv.Atoi(parts[1])
		} else {
			parts := strings.Fields(line) // "x00 AND y00 -> z00"
			gates[parts[4]] = Gate{parts[0], parts[1], parts[2]}
		}
	}

	// Part 2 needs the input wires, so note them before part 1 fills in the rest
	for wire := range wires {
		if wire[0] == 'x' {
			xWires = append(xWires, wire)
		}
	}

	// z00 is the least significant bit
	zCount := 0
	part1Res := 0
	for wire := range gates {
		if wire[0] == 'z' {
			bit, _ := strconv.Atoi(wire[1:])
			part1Res |= value(wire) << bit
			zCount++
		}
	}
	fmt.Printf("Part 1 res: %d\n", part1Res)

	// Part 2: the circuit should be a ripple-carry adder, where every bit i > 0
	// is built from the same five gates:
	//   x_i XOR y_i -> partial          x_i AND y_i -> direct carry
	//   partial XOR carry_in -> z_i     partial AND carry_in -> chained carry
	//   direct carry OR chained carry -> carry_out
	// A swapped output wire breaks that pattern, so look for gates whose output
	// isn't used the way its type requires.
	lastZ = wireName("z", len(xWires))

	// An adder has one output bit per input bit plus the final carry; the
	// examples don't, so there's nothing to fix in them
	if zCount != len(xWires)+1 {
		fmt.Println("Part 2: this circuit isn't an adder")
		return
	}

	suspects := findSuspects()

	// Double check the suspects by finding the swaps that make it add correctly
	if somePairingWorks(suspects, gates) {
		fmt.Printf("Part 2 res: %s\n", strings.Join(suspects, ","))
	} else {
		fmt.Println("Part 2: no pairing of the suspicious wires makes the circuit add correctly")
	}
}
