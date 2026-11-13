import java.nio.file.*;
import java.util.*;

public class Day5 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static Map<Integer, Set<Integer>> rulesAfter = new HashMap<>();
    static Map<Integer, Set<Integer>> rulesBefore = new HashMap<>();

    static int part2(List<Integer> line) {
        List<Integer> goodSorting = new ArrayList<>();  // Reversed
        Deque<Integer> queue = new ArrayDeque<>();
        Map<Integer, Integer> mapping = new HashMap<>();
        for (int v : line) {
            Set<Integer> common = new HashSet<>(rulesBefore.getOrDefault(v, Set.of()));
            common.retainAll(line);
            mapping.put(v, common.size());
        }
        for (int elem : line) {
            if (mapping.get(elem) == 0) queue.add(elem);
        }
        while (!queue.isEmpty()) {
            int curr = queue.poll();
            goodSorting.add(curr);
            for (int val : rulesAfter.getOrDefault(curr, Set.of())) {
                if (mapping.containsKey(val)) {
                    mapping.put(val, mapping.get(val) - 1);
                    if (mapping.get(val) == 0) queue.add(val);
                }
            }
        }
        return goodSorting.get(goodSorting.size() / 2);
    }

    static int part1(List<Integer> line) {
        for (int i = 0; i < line.size(); i++) {
            Set<Integer> rules = rulesBefore.getOrDefault(line.get(i), Set.of());
            for (int j = 0; j < i; j++) {
                if (rules.contains(line.get(j))) return 0;
            }
        }
        return line.get(line.size() / 2);
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        int part1Res = 0;
        int part2Res = 0;
        boolean addingRules = true;
        for (String line : fileContent) {
            if (line.isEmpty()) {
                addingRules = false;
                continue;
            }
            if (addingRules) {
                String[] parts = line.split("\\|");
                int x = Integer.parseInt(parts[0]), y = Integer.parseInt(parts[1]);
                rulesBefore.computeIfAbsent(x, key -> new HashSet<>()).add(y);
                rulesAfter.computeIfAbsent(y, key -> new HashSet<>()).add(x);
            } else {
                List<Integer> pages = new ArrayList<>();
                for (String page : line.split(",")) pages.add(Integer.parseInt(page));
                int res = part1(pages);
                part1Res += res;
                if (res == 0) part2Res += part2(pages);
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
