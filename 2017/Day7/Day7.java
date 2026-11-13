import java.nio.file.*;
import java.util.*;

public class Day7 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static Map<String, Integer> weights = new HashMap<>();
    static Map<String, List<String>> children = new HashMap<>();

    static int towerWeight(String name) {
        int total = weights.get(name);
        for (String child : children.get(name)) total += towerWeight(child);
        return total;
    }

    static int fixedWeight(String name, int target) {
        List<String> above = children.get(name);
        List<Integer> towers = new ArrayList<>();
        for (String child : above) towers.add(towerWeight(child));

        // The odd tower out is the only one with a weight nobody else has
        for (int i = 0; i < towers.size(); i++) {
            if (Collections.frequency(towers, towers.get(i)) == 1 && towers.size() > 2) {
                int tower = towers.get(i);
                int other = towers.stream().filter(value -> value != tower).findFirst().get();
                return fixedWeight(above.get(i), other);
            }
        }
        // The disc above is balanced, so this program is the wrong one
        return weights.get(name) + target - towerWeight(name);
    }

    public static void main(String[] args) throws Exception {
        Set<String> held = new HashSet<>();
        for (String line : readLines(args[0])) {
            // e.g. "fwft (72) -> ktlj, cntj, xhth"
            String[] words = line.replace(",", "").split(" ");
            String name = words[0];
            weights.put(name, Integer.parseInt(words[1].substring(1, words[1].length() - 1)));
            List<String> above = new ArrayList<>();
            for (int i = 3; i < words.length; i++) above.add(words[i]);
            children.put(name, above);
            held.addAll(above);
        }

        // The bottom program is the only one nobody holds
        String part1Res = "";
        for (String name : weights.keySet()) {
            if (!held.contains(name)) part1Res = name;
        }
        int part2Res = fixedWeight(part1Res, towerWeight(part1Res));

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
