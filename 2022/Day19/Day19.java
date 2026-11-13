import java.nio.file.*;
import java.util.*;
import java.util.regex.*;

public class Day19 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    // Every number in the text, with its sign
    static List<Long> numbers(String text) {
        List<Long> nums = new ArrayList<>();
        Matcher matcher = Pattern.compile("-?[0-9]+").matcher(text);
        while (matcher.find()) nums.add(Long.parseLong(matcher.group()));
        return nums;
    }

    record Blueprint(int id, int oreOre, int clayOre, int obsidianOre, int obsidianClay, int geodeOre, int geodeObsidian) {}

    static int best;

    static int ceilDiv(int a, int b) {
        return a <= 0 ? 0 : (a + b - 1) / b;
    }

    // Instead of going minute by minute, decide which robot to build next and jump to when it is ready.
    // A geode robot is counted as all the geodes it will open, so geodes need no other state.
    static void search(Blueprint b, int time, int ore, int clay, int obsidian, int oreRobots, int clayRobots, int obsidianRobots, int geodes) {
        best = Math.max(best, geodes);
        // Even building a geode robot every minute from now on would not be enough
        if (geodes + time * (time - 1) / 2 <= best) return;

        if (obsidianRobots > 0) {
            int wait = Math.max(ceilDiv(b.geodeOre() - ore, oreRobots), ceilDiv(b.geodeObsidian() - obsidian, obsidianRobots)) + 1;
            if (wait < time) {
                search(b, time - wait, ore + oreRobots * wait - b.geodeOre(), clay + clayRobots * wait,
                       obsidian + obsidianRobots * wait - b.geodeObsidian(), oreRobots, clayRobots, obsidianRobots, geodes + time - wait);
            }
        }
        if (clayRobots > 0 && obsidianRobots < b.geodeObsidian()) {
            int wait = Math.max(ceilDiv(b.obsidianOre() - ore, oreRobots), ceilDiv(b.obsidianClay() - clay, clayRobots)) + 1;
            if (wait < time) {
                search(b, time - wait, ore + oreRobots * wait - b.obsidianOre(), clay + clayRobots * wait - b.obsidianClay(),
                       obsidian + obsidianRobots * wait, oreRobots, clayRobots, obsidianRobots + 1, geodes);
            }
        }
        // No need for more robots of a type than what can be spent in a minute
        if (clayRobots < b.obsidianClay()) {
            int wait = ceilDiv(b.clayOre() - ore, oreRobots) + 1;
            if (wait < time) {
                search(b, time - wait, ore + oreRobots * wait - b.clayOre(), clay + clayRobots * wait,
                       obsidian + obsidianRobots * wait, oreRobots, clayRobots + 1, obsidianRobots, geodes);
            }
        }
        int maxOre = Math.max(Math.max(b.oreOre(), b.clayOre()), Math.max(b.obsidianOre(), b.geodeOre()));
        if (oreRobots < maxOre) {
            int wait = ceilDiv(b.oreOre() - ore, oreRobots) + 1;
            if (wait < time) {
                search(b, time - wait, ore + oreRobots * wait - b.oreOre(), clay + clayRobots * wait,
                       obsidian + obsidianRobots * wait, oreRobots + 1, clayRobots, obsidianRobots, geodes);
            }
        }
    }

    static int mostGeodes(Blueprint blueprint, int time) {
        best = 0;
        search(blueprint, time, 0, 0, 0, 1, 0, 0, 0);
        return best;
    }

    public static void main(String[] args) throws Exception {
        // Every blueprint has 7 numbers, whatever the line breaks are
        List<Long> nums = numbers(readText(args[0]));
        List<Blueprint> blueprints = new ArrayList<>();
        for (int i = 0; i + 6 < nums.size(); i += 7) {
            blueprints.add(new Blueprint(nums.get(i).intValue(), nums.get(i + 1).intValue(), nums.get(i + 2).intValue(),
                nums.get(i + 3).intValue(), nums.get(i + 4).intValue(), nums.get(i + 5).intValue(), nums.get(i + 6).intValue()));
        }

        int part1Res = 0;
        for (Blueprint blueprint : blueprints) part1Res += blueprint.id() * mostGeodes(blueprint, 24);

        int part2Res = 1;
        for (int i = 0; i < Math.min(3, blueprints.size()); i++) part2Res *= mostGeodes(blueprints.get(i), 32);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
