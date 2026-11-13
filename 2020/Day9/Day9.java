import java.nio.file.*;
import java.util.*;

public class Day9 {
    static boolean isSumOfTwo(long target, long[] numbers, int start, int end) {
        Set<Long> seen = new HashSet<>();
        for (int i = start; i < end; i++) seen.add(numbers[i]);
        for (int i = start; i < end; i++) {
            long other = target - numbers[i];
            if (other != numbers[i] && seen.contains(other)) return true;
        }
        return false;
    }

    public static void main(String[] args) throws Exception {
        long[] numbers = Arrays.stream(Files.readString(Path.of(args[0])).strip().split("\n")).mapToLong(Long::parseLong).toArray();
        int preamble = numbers.length < 100 ? 5 : 25;  // the example uses a shorter preamble

        long part1Res = 0;
        long part2Res = 0;

        for (int i = preamble; i < numbers.length; i++) {
            if (!isSumOfTwo(numbers[i], numbers, i - preamble, i)) {
                part1Res = numbers[i];
                break;
            }
        }

        // Part 2: all numbers are positive, so a window that grows on the right
        // when the sum is short and shrinks on the left when it is too big finds the range
        int start = 0;
        long total = 0;
        for (int end = 0; end < numbers.length; end++) {
            total += numbers[end];
            while (total > part1Res) {
                total -= numbers[start];
                start++;
            }
            if (total == part1Res && end > start) {
                long[] window = Arrays.copyOfRange(numbers, start, end + 1);
                part2Res = Arrays.stream(window).min().getAsLong() + Arrays.stream(window).max().getAsLong();
                break;
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
