import java.nio.file.*;
import java.util.*;

public class Day10 {
    public static void main(String[] args) throws Exception {
        List<Integer> adapters = new ArrayList<>(List.of(0));  // the outlet
        for (String line : Files.readString(Path.of(args[0])).strip().split("\n")) adapters.add(Integer.parseInt(line));
        Collections.sort(adapters);
        int device = adapters.get(adapters.size() - 1) + 3;
        adapters.add(device);

        long ones = 0;
        long threes = 0;
        for (int i = 1; i < adapters.size(); i++) {
            int difference = adapters.get(i) - adapters.get(i - 1);
            if (difference == 1) ones++;
            if (difference == 3) threes++;
        }
        long part1Res = ones * threes;

        // Part 2: the ways to reach an adapter are the sum of the ways to reach
        // the adapters up to 3 jolts below it
        Map<Integer, Long> ways = new HashMap<>();
        ways.put(0, 1L);
        for (int i = 1; i < adapters.size(); i++) {
            int adapter = adapters.get(i);
            long total = 0;
            for (int step = 1; step <= 3; step++) total += ways.getOrDefault(adapter - step, 0L);
            ways.put(adapter, total);
        }
        long part2Res = ways.get(device);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
