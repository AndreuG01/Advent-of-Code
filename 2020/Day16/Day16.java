import java.nio.file.*;
import java.util.*;

public class Day16 {
    record Rule(String field, int low1, int high1, int low2, int high2) {
        boolean fits(int value) {
            return (low1 <= value && value <= high1) || (low2 <= value && value <= high2);
        }
    }

    static int[] parseTicket(String line) {
        return Arrays.stream(line.split(",")).mapToInt(Integer::parseInt).toArray();
    }

    public static void main(String[] args) throws Exception {
        String[] blocks = Files.readString(Path.of(args[0])).strip().split("\n\n");

        List<Rule> rules = new ArrayList<>();
        for (String line : blocks[0].split("\n")) {
            // e.g. "class: 1-3 or 5-7"
            String[] parts = line.split(": ");
            String[] limits = parts[1].split(" or |-");
            rules.add(new Rule(parts[0], Integer.parseInt(limits[0]), Integer.parseInt(limits[1]),
                               Integer.parseInt(limits[2]), Integer.parseInt(limits[3])));
        }

        int[] myTicket = parseTicket(blocks[1].split("\n")[1]);
        String[] nearbyLines = blocks[2].split("\n");

        long part1Res = 0;
        long part2Res = 1;

        List<int[]> validTickets = new ArrayList<>();
        for (int i = 1; i < nearbyLines.length; i++) {
            int[] ticket = parseTicket(nearbyLines[i]);
            boolean valid = true;
            for (int value : ticket) {
                if (rules.stream().noneMatch(rule -> rule.fits(value))) {
                    part1Res += value;
                    valid = false;
                }
            }
            if (valid) validTickets.add(ticket);
        }

        // Part 2: each field starts with the positions where all the tickets fit...
        List<Set<Integer>> candidates = new ArrayList<>();
        for (Rule rule : rules) {
            Set<Integer> options = new HashSet<>();
            for (int position = 0; position < myTicket.length; position++) {
                final int current = position;
                if (validTickets.stream().allMatch(ticket -> rule.fits(ticket[current]))) options.add(position);
            }
            candidates.add(options);
        }

        // ...and a field with only one position left takes it from the others
        Map<Integer, Integer> positions = new HashMap<>();
        while (positions.size() < rules.size()) {
            for (int i = 0; i < rules.size(); i++) {
                if (candidates.get(i).size() == 1) {
                    int position = candidates.get(i).iterator().next();
                    positions.put(i, position);
                    for (Set<Integer> other : candidates) other.remove(position);
                }
            }
        }

        for (var entry : positions.entrySet()) {
            if (rules.get(entry.getKey()).field().startsWith("departure")) part2Res *= myTicket[entry.getValue()];
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
