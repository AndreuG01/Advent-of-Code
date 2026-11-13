import java.nio.file.*;
import java.util.*;

public class Day24 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    record Gate(String a, String op, String b) {}

    static Map<String, Long> wires = new TreeMap<>();
    static Map<String, Gate> gates = new TreeMap<>();
    static int numBits;
    static String lastZ;

    static long operation(String op, long a, long b) {
        if (op.equals("AND")) return a & b;
        if (op.equals("OR")) return a | b;
        return a ^ b;
    }

    static long value(String wire) {
        // There are no loops, so a wire's value can be worked out by first working
        // out the inputs of the gate that drives it
        if (!wires.containsKey(wire)) {
            Gate gate = gates.get(wire);
            wires.put(wire, operation(gate.op, value(gate.a), value(gate.b)));
        }
        return wires.get(wire);
    }

    static boolean isInput(String wire) {
        return wire.startsWith("x") || wire.startsWith("y");
    }

    static boolean firstBit(String a, String b) {
        return (a.equals("x00") && b.equals("y00")) || (a.equals("y00") && b.equals("x00"));
    }

    static String wireName(String prefix, int i) {
        return String.format("%s%02d", prefix, i);
    }

    static Set<String> findSuspects() {
        // wire -> operations of the gates that read it
        Map<String, Set<String>> readers = new HashMap<>();
        for (Gate gate : gates.values()) {
            readers.computeIfAbsent(gate.a, key -> new HashSet<>()).add(gate.op);
            readers.computeIfAbsent(gate.b, key -> new HashSet<>()).add(gate.op);
        }

        Set<String> suspects = new TreeSet<>();
        for (Map.Entry<String, Gate> entry : gates.entrySet()) {
            String out = entry.getKey();
            String a = entry.getValue().a, op = entry.getValue().op, b = entry.getValue().b;
            boolean isZ = out.startsWith("z");
            Set<String> readBy = readers.getOrDefault(out, Set.of());
            // Every output bit is an XOR except the last one, which is the final carry
            if (isZ && !out.equals(lastZ) && !op.equals("XOR")) suspects.add(out);
            if (out.equals(lastZ) && !op.equals("OR")) suspects.add(out);
            // An XOR of two internal wires can only be the one producing a z bit
            if (op.equals("XOR") && !isInput(a) && !isZ) suspects.add(out);
            // The partial sum of x_i and y_i has to go into the XOR of the next level
            if (op.equals("XOR") && isInput(a) && !firstBit(a, b) && !readBy.contains("XOR")) suspects.add(out);
            // Both carry halves are only combined by an OR (except bit 0, whose
            // carry goes straight into bit 1)
            if (op.equals("AND") && !firstBit(a, b) && !readBy.equals(Set.of("OR"))) suspects.add(out);
        }
        return suspects;
    }

    // A bad swap can create a loop, which a correct adder never has: -1 reports it
    static long evaluate(Map<String, Gate> gates, Map<String, Long> values, String wire, int depth) {
        Long known = values.get(wire);
        if (known != null) return known;
        if (depth > gates.size()) return -1;
        Gate gate = gates.get(wire);
        long a = evaluate(gates, values, gate.a, depth + 1);
        if (a < 0) return -1;
        long b = evaluate(gates, values, gate.b, depth + 1);
        if (b < 0) return -1;
        long res = operation(gate.op, a, b);
        values.put(wire, res);
        return res;
    }

    static long add(Map<String, Gate> gates, long x, long y) {
        Map<String, Long> values = new HashMap<>();
        for (int i = 0; i < numBits; i++) {
            values.put(wireName("x", i), x >> i & 1);
            values.put(wireName("y", i), y >> i & 1);
        }
        long total = 0;
        for (int i = 0; i <= numBits; i++) {
            long bit = evaluate(gates, values, wireName("z", i), 0);
            if (bit < 0) return -1;
            total |= bit << i;
        }
        return total;
    }

    static boolean addsCorrectly(Map<String, Gate> gates) {
        Random rng = new Random(0);
        long limit = (1L << numBits) - 1;
        List<long[]> tests = new ArrayList<>(List.of(new long[] {limit, 1}, new long[] {limit, limit}, new long[] {0, 0}));
        for (int i = 0; i < 30; i++) {
            tests.add(new long[] {rng.nextLong() & limit, rng.nextLong() & limit});
        }
        for (long[] test : tests) {
            if (add(gates, test[0], test[1]) != test[0] + test[1]) return false;
        }
        return true;
    }

    // Tries every way of splitting the wires into pairs, swapping them on top of the circuit
    static boolean somePairingWorks(List<String> items, Map<String, Gate> swapped) {
        if (items.isEmpty()) return addsCorrectly(swapped);
        String first = items.get(0);
        List<String> rest = items.subList(1, items.size());
        for (int i = 0; i < rest.size(); i++) {
            List<String> remaining = new ArrayList<>(rest);
            String other = remaining.remove(i);
            Map<String, Gate> next = new HashMap<>(swapped);
            next.put(first, swapped.get(other));
            next.put(other, swapped.get(first));
            if (somePairingWorks(remaining, next)) return true;
        }
        return false;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        boolean readingValues = true;
        for (String line : fileContent) {
            if (line.isEmpty()) {
                readingValues = false;
            } else if (readingValues) {
                String[] parts = line.split(": ");
                wires.put(parts[0], Long.parseLong(parts[1]));
            } else {
                String[] parts = line.split(" ");  // "x00 AND y00 -> z00"
                gates.put(parts[4], new Gate(parts[0], parts[1], parts[2]));
            }
        }

        // z00 is the least significant bit
        int zCount = 0;
        long part1Res = 0;
        for (String wire : gates.keySet()) {
            if (wire.startsWith("z")) {
                part1Res |= value(wire) << Integer.parseInt(wire.substring(1));
                zCount++;
            }
        }
        System.out.println("Part 1 res: " + part1Res);

        // Part 2: the circuit should be a ripple-carry adder, where every bit i > 0
        // is built from the same five gates:
        //   x_i XOR y_i -> partial          x_i AND y_i -> direct carry
        //   partial XOR carry_in -> z_i     partial AND carry_in -> chained carry
        //   direct carry OR chained carry -> carry_out
        // A swapped output wire breaks that pattern, so look for gates whose output
        // isn't used the way its type requires.
        numBits = (int) wires.keySet().stream().filter(wire -> wire.startsWith("x")).count();
        lastZ = wireName("z", numBits);

        // An adder has one output bit per input bit plus the final carry; the
        // examples don't, so there's nothing to fix in them
        if (zCount != numBits + 1) {
            System.out.println("Part 2: this circuit isn't an adder");
            return;
        }

        List<String> suspects = new ArrayList<>(findSuspects());

        // Double check the suspects by finding the swaps that make it add correctly
        if (somePairingWorks(suspects, gates)) {
            System.out.println("Part 2 res: " + String.join(",", suspects));
        } else {
            System.out.println("Part 2: no pairing of the suspicious wires makes the circuit add correctly");
        }
    }
}
