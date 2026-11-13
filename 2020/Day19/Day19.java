import java.nio.file.*;
import java.util.*;

public class Day19 {
    // A rule is a letter, or a list of options, each a list of rule numbers
    static Map<Integer, Character> letters = new HashMap<>();
    static Map<Integer, List<List<Integer>>> rules = new HashMap<>();
    static String[] messages;

    // Returns every position where the rule can end when it starts at pos
    static Set<Integer> match(int rule, String message, int pos) {
        Set<Integer> ends = new HashSet<>();
        if (pos >= message.length()) return ends;
        if (letters.containsKey(rule)) {
            if (message.charAt(pos) == letters.get(rule)) ends.add(pos + 1);
            return ends;
        }

        for (List<Integer> option : rules.get(rule)) {
            Set<Integer> positions = new HashSet<>(List.of(pos));
            for (int subRule : option) {
                Set<Integer> newPositions = new HashSet<>();
                for (int start : positions) newPositions.addAll(match(subRule, message, start));
                positions = newPositions;
            }
            ends.addAll(positions);
        }
        return ends;
    }

    static int countValid() {
        int res = 0;
        for (String message : messages) {
            if (match(0, message, 0).contains(message.length())) res++;
        }
        return res;
    }

    public static void main(String[] args) throws Exception {
        String[] blocks = Files.readString(Path.of(args[0])).strip().split("\n\n");
        messages = blocks[1].split("\n");

        for (String line : blocks[0].split("\n")) {
            String[] parts = line.split(": ");
            int number = Integer.parseInt(parts[0]);
            if (parts[1].startsWith("\"")) {
                letters.put(number, parts[1].charAt(1));
                continue;
            }
            List<List<Integer>> options = new ArrayList<>();
            for (String option : parts[1].split(" \\| ")) {
                List<Integer> subRules = new ArrayList<>();
                for (String value : option.split(" ")) subRules.add(Integer.parseInt(value));
                options.add(subRules);
            }
            rules.put(number, options);
        }

        int part1Res = countValid();

        // Part 2: the loops are fine, because every rule uses at least one letter
        // before going back to itself, so the matching always ends
        rules.put(8, List.of(List.of(42), List.of(42, 8)));
        rules.put(11, List.of(List.of(42, 31), List.of(42, 11, 31)));
        int part2Res = countValid();

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
