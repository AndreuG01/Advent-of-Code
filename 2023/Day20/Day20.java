import java.nio.file.*;
import java.util.*;

public class Day20 {
    record Pulse(String source, String name, boolean high) {}

    static Map<String, Character> types = new HashMap<>();  // name -> '%', '&' or 'b'
    static Map<String, List<String>> destinations = new HashMap<>();
    static Map<String, Boolean> flipFlops = new HashMap<>();
    static Map<String, Map<String, Boolean>> memory = new HashMap<>();

    // rx is fed by a single conjunction: it gets a low pulse when all the inputs of that
    // conjunction send a high pulse at once. Each input does so with its own period
    static String feeder = null;
    static Map<String, Long> firstHigh = new HashMap<>();  // input of the feeder -> first button press in which it sends a high pulse

    static long gcd(long a, long b) {
        return b == 0 ? a : gcd(b, a % b);
    }

    // Returns the number of low and high pulses sent
    static long[] pushButton(long press) {
        long low = 0;
        long high = 0;
        Deque<Pulse> queue = new ArrayDeque<>();
        queue.add(new Pulse("button", "broadcaster", false));
        while (!queue.isEmpty()) {
            Pulse curr = queue.poll();
            String name = curr.name;
            if (curr.high) {
                high++;
                if (name.equals(feeder)) firstHigh.putIfAbsent(curr.source, press);
            } else {
                low++;
            }

            if (!types.containsKey(name)) continue;  // An untyped module, like output

            boolean newPulse = curr.high;
            if (types.get(name) == '%') {
                if (curr.high) continue;
                flipFlops.put(name, !flipFlops.get(name));
                newPulse = flipFlops.get(name);
            } else if (types.get(name) == '&') {
                memory.get(name).put(curr.source, curr.high);
                newPulse = memory.get(name).containsValue(false);
            }

            for (String target : destinations.get(name)) queue.add(new Pulse(name, target, newPulse));
        }
        return new long[]{low, high};
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = Files.readString(Path.of(args[0])).strip().lines().toList();

        for (String line : fileContent) {
            String[] parts = line.split(" -> ");
            String name = parts[0];
            if (name.equals("broadcaster")) {
                types.put(name, 'b');
            } else {
                types.put(name.substring(1), name.charAt(0));
                if (name.charAt(0) == '%') flipFlops.put(name.substring(1), false);
                else memory.put(name.substring(1), new HashMap<>());
                name = name.substring(1);
            }
            destinations.put(name, List.of(parts[1].split(", ")));
        }

        for (var entry : destinations.entrySet()) {
            for (String target : entry.getValue()) {
                if (memory.containsKey(target)) memory.get(target).put(entry.getKey(), false);
                if (target.equals("rx")) feeder = entry.getKey();
            }
        }

        long totalLow = 0;
        long totalHigh = 0;
        for (long press = 1; press <= 1000; press++) {
            long[] pulses = pushButton(press);
            totalLow += pulses[0];
            totalHigh += pulses[1];
        }
        long part1Res = totalLow * totalHigh;

        // The examples have no rx module
        long part2Res = 0;
        if (feeder != null) {
            long press = 1000;
            while (firstHigh.size() < memory.get(feeder).size()) {
                press++;
                pushButton(press);
            }
            part2Res = 1;
            for (long value : firstHigh.values()) part2Res = part2Res / gcd(part2Res, value) * value;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
