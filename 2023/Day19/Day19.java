import java.nio.file.*;
import java.util.*;

public class Day19 {
    // category is the position in "xmas", -1 for the last rule of a workflow
    record Rule(int category, char operator, long value, String target) {}

    static final String CATEGORIES = "xmas";
    static Map<String, List<Rule>> workflows = new HashMap<>();

    static boolean isAccepted(long[] part) {
        String name = "in";
        while (!name.equals("A") && !name.equals("R")) {
            for (Rule rule : workflows.get(name)) {
                if (rule.category == -1
                        || (rule.operator == '<' && part[rule.category] < rule.value)
                        || (rule.operator == '>' && part[rule.category] > rule.value)) {
                    name = rule.target;
                    break;
                }
            }
        }
        return name.equals("A");
    }

    // ranges[category] = {lowest, highest} of the parts still in this branch
    static long countAccepted(String name, long[][] ranges) {
        if (name.equals("R")) return 0;
        if (name.equals("A")) {
            long res = 1;
            for (long[] range : ranges) res *= range[1] - range[0] + 1;
            return res;
        }

        long res = 0;
        for (Rule rule : workflows.get(name)) {
            if (rule.category == -1) {
                res += countAccepted(rule.target, ranges);
                break;
            }

            long low = ranges[rule.category][0];
            long high = ranges[rule.category][1];
            long[] matching;
            long[] rest;
            if (rule.operator == '<') {
                matching = new long[]{low, Math.min(high, rule.value - 1)};
                rest = new long[]{Math.max(low, rule.value), high};
            } else {
                matching = new long[]{Math.max(low, rule.value + 1), high};
                rest = new long[]{low, Math.min(high, rule.value)};
            }

            if (matching[0] <= matching[1]) {
                long[][] newRanges = ranges.clone();
                newRanges[rule.category] = matching;
                res += countAccepted(rule.target, newRanges);
            }
            if (rest[0] > rest[1]) break;
            ranges = ranges.clone();
            ranges[rule.category] = rest;
        }
        return res;
    }

    public static void main(String[] args) throws Exception {
        String[] blocks = Files.readString(Path.of(args[0])).strip().split("\n\n");

        for (String line : blocks[0].split("\n")) {
            String[] pieces = line.substring(0, line.length() - 1).split("\\{");
            List<Rule> rules = new ArrayList<>();
            for (String rule : pieces[1].split(",")) {
                if (rule.contains(":")) {
                    String[] halves = rule.split(":");
                    String condition = halves[0];
                    rules.add(new Rule(CATEGORIES.indexOf(condition.charAt(0)), condition.charAt(1),
                                       Long.parseLong(condition.substring(2)), halves[1]));
                } else {
                    rules.add(new Rule(-1, ' ', 0, rule));
                }
            }
            workflows.put(pieces[0], rules);
        }

        long part1Res = 0;
        for (String line : blocks[1].split("\n")) {
            long[] part = new long[4];
            for (String rating : line.substring(1, line.length() - 1).split(",")) {
                part[CATEGORIES.indexOf(rating.charAt(0))] = Long.parseLong(rating.substring(2));
            }

            if (isAccepted(part)) part1Res += part[0] + part[1] + part[2] + part[3];
        }

        long part2Res = countAccepted("in", new long[][]{{1, 4000}, {1, 4000}, {1, 4000}, {1, 4000}});

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
