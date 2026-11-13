import java.nio.file.*;
import java.util.*;

public class Day6 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    public static void main(String[] args) throws Exception {
        int[] banks = Arrays.stream(readText(args[0]).split("\\s+")).mapToInt(Integer::parseInt).toArray();

        int part1Res = 0;

        // seen[configuration] = cycle in which it first appeared
        Map<String, Integer> seen = new HashMap<>();
        while (!seen.containsKey(Arrays.toString(banks))) {
            seen.put(Arrays.toString(banks), part1Res);
            int position = 0;
            for (int i = 1; i < banks.length; i++) {
                if (banks[i] > banks[position]) position = i;  // the lowest bank on ties
            }
            int blocks = banks[position];
            banks[position] = 0;
            for (int i = 0; i < blocks; i++) {
                position = (position + 1) % banks.length;
                banks[position]++;
            }
            part1Res++;
        }
        int part2Res = part1Res - seen.get(Arrays.toString(banks));

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
