import java.nio.file.*;
import java.util.*;

public class Day11 {
    static String inputPath;

    static String readText() throws Exception {
        return Files.readString(Path.of(inputPath)).stripTrailing();
    }

    static List<String> readLines() throws Exception {
        return readText().lines().toList();
    }

    // Every integer in a line, with its sign when it has one
    static long[] numbersIn(String line) {
        List<Long> numbers = new ArrayList<>();
        int i = 0;
        while (i < line.length()) {
            boolean negative = line.charAt(i) == '-' && i + 1 < line.length() && Character.isDigit(line.charAt(i + 1));
            if (Character.isDigit(line.charAt(i)) || negative) {
                int end = i + (negative ? 1 : 0);
                long value = 0;
                while (end < line.length() && Character.isDigit(line.charAt(end))) {
                    value = value * 10 + line.charAt(end) - '0';
                    end++;
                }
                numbers.add(negative ? -value : value);
                i = end;
            } else {
                i++;
            }
        }
        return numbers.stream().mapToLong(Long::longValue).toArray();
    }

    static final int SIZE = 300;
    static int serial;
    static int[][] sums = new int[SIZE + 1][SIZE + 1];

    static int powerLevel(int x, int y) {
        int rackId = x + 10;
        int power = (rackId * y + serial) * rackId;
        return (power / 100) % 10 - 5;
    }

    static int[] bestSquare(int size) {
        int[] best = {-1000000000, 0, 0};
        for (int y = 1; y <= SIZE - size + 1; y++) {
            for (int x = 1; x <= SIZE - size + 1; x++) {
                int total = sums[y + size - 1][x + size - 1] - sums[y - 1][x + size - 1] - sums[y + size - 1][x - 1] + sums[y - 1][x - 1];
                if (total > best[0]) best = new int[] {total, x, y};
            }
        }
        return best;
    }

    public static void main(String[] args) throws Exception {
        inputPath = args[0];
        serial = Integer.parseInt(readText());

        // sums[y][x] = total power of the rectangle from (1, 1) to (x, y), so that the
        // total of any square takes four lookups
        for (int y = 1; y <= SIZE; y++) {
            for (int x = 1; x <= SIZE; x++) {
                sums[y][x] = powerLevel(x, y) + sums[y - 1][x] + sums[y][x - 1] - sums[y - 1][x - 1];
            }
        }

        int[] first = bestSquare(3);
        String part1Res = first[1] + "," + first[2];

        String part2Res = "";
        int bestTotal = -1000000000;
        for (int size = 1; size <= SIZE; size++) {
            int[] best = bestSquare(size);
            if (best[0] > bestTotal) {
                bestTotal = best[0];
                part2Res = best[1] + "," + best[2] + "," + size;
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
