import java.nio.file.*;
import java.util.*;

public class Day8 {
    static String instructions;
    static Map<String, String[]> positions = new HashMap<>();

    static long gcd(long a, long b) {
        return b == 0 ? a : gcd(b, a % b);
    }

    static long solve(List<String> startNodes) {
        long res = 1;
        for (String node : startNodes) {
            long numSteps = 0;
            String searchPos = node;
            while (!searchPos.endsWith("Z")) {
                char dir = instructions.charAt((int) (numSteps % instructions.length()));
                searchPos = positions.get(searchPos)[dir == 'L' ? 0 : 1];
                numSteps++;
            }
            res = res / gcd(res, numSteps) * numSteps;
        }
        return res;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = Files.readString(Path.of(args[0])).strip().lines().toList();

        instructions = fileContent.get(0);
        for (String line : fileContent.subList(2, fileContent.size())) {
            positions.put(line.substring(0, 3), new String[]{line.substring(7, 10), line.substring(12, 15)});
        }

        List<String> part2Start = new ArrayList<>();
        for (String node : positions.keySet()) {
            if (node.endsWith("A")) part2Start.add(node);
        }

        // The second example has no AAA node, so part 1 only runs when it exists
        long part1Res = positions.containsKey("AAA") ? solve(List.of("AAA")) : 0;
        long part2Res = solve(part2Start);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
