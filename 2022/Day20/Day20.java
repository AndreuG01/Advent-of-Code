import java.nio.file.*;
import java.util.*;

public class Day20 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static long groveCoordinates(List<Long> numbers, long key, int rounds) {
        int n = numbers.size();
        // Numbers repeat, so what moves around are their original positions
        int[] order = new int[n];
        for (int i = 0; i < n; i++) order[i] = i;

        for (int round = 0; round < rounds; round++) {
            for (int i = 0; i < n; i++) {
                int position = 0;
                while (order[position] != i) position += 1;
                int target = (int) Math.floorMod(position + numbers.get(i) * key, (long) (n - 1));
                // Close the gap and open a new one at target
                if (target > position) System.arraycopy(order, position + 1, order, position, target - position);
                else System.arraycopy(order, target, order, target + 1, position - target);
                order[target] = i;
            }
        }

        int zero = numbers.indexOf(0L);
        int zeroPosition = 0;
        while (order[zeroPosition] != zero) zeroPosition += 1;
        long total = 0;
        for (int offset : new int[] {1000, 2000, 3000}) total += numbers.get(order[(zeroPosition + offset) % n]) * key;
        return total;
    }

    public static void main(String[] args) throws Exception {
        List<Long> numbers = new ArrayList<>();
        for (String line : readLines(args[0])) numbers.add(Long.parseLong(line));

        long part1Res = groveCoordinates(numbers, 1, 1);
        long part2Res = groveCoordinates(numbers, 811589153L, 10);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
