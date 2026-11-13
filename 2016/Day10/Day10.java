import java.nio.file.*;
import java.util.*;

public class Day10 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    record Target(String kind, int number) {}

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        int part1Res = 0;

        // The chips part 1 asks about: the example uses other values
        boolean isExample = args[0].contains("example");
        int wantedLow = isExample ? 2 : 17, wantedHigh = isExample ? 5 : 61;

        Map<String, Map<Integer, List<Integer>>> chips = new HashMap<>();
        chips.put("bot", new HashMap<>());
        chips.put("output", new HashMap<>());
        Map<Integer, Target[]> rules = new HashMap<>();
        for (String line : fileContent) {
            String[] words = line.split(" ");
            if (words[0].equals("value")) {
                // e.g. "value 5 goes to bot 2"
                chips.get("bot").computeIfAbsent(Integer.parseInt(words[5]), k -> new ArrayList<>()).add(Integer.parseInt(words[1]));
            } else {
                // e.g. "bot 2 gives low to bot 1 and high to output 0"
                rules.put(Integer.parseInt(words[1]), new Target[] {
                    new Target(words[5], Integer.parseInt(words[6])),
                    new Target(words[10], Integer.parseInt(words[11])),
                });
            }
        }

        // Only a bot holding two chips can act, and each bot does so exactly once
        Deque<Integer> ready = new ArrayDeque<>();
        for (var entry : chips.get("bot").entrySet()) {
            if (entry.getValue().size() == 2) ready.push(entry.getKey());
        }
        while (!ready.isEmpty()) {
            int bot = ready.pop();
            List<Integer> held = chips.get("bot").get(bot);
            int low = Collections.min(held), high = Collections.max(held);
            held.clear();
            if (low == wantedLow && high == wantedHigh) part1Res = bot;

            int[] values = {low, high};
            for (int i = 0; i < 2; i++) {
                Target target = rules.get(bot)[i];
                List<Integer> list = chips.get(target.kind()).computeIfAbsent(target.number(), k -> new ArrayList<>());
                list.add(values[i]);
                if (target.kind().equals("bot") && list.size() == 2) ready.push(target.number());
            }
        }

        Map<Integer, List<Integer>> outputs = chips.get("output");
        int part2Res = outputs.get(0).get(0) * outputs.get(1).get(0) * outputs.get(2).get(0);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
