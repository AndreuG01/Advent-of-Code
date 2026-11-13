import java.nio.file.*;
import java.util.*;

public class Day16 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static int[] phase(int[] signal) {
        // The pattern of output i is blocks of i + 1 values: 0, 1, 0, -1.
        // With running sums, each block is a single subtraction
        int size = signal.length;
        int[] sums = new int[size + 1];
        for (int i = 0; i < size; i++) sums[i + 1] = sums[i] + signal[i];
        int[] result = new int[size];
        for (int i = 0; i < size; i++) {
            int block = i + 1;
            int total = 0;
            int sign = 1;
            for (int start = i; start < size; start += 2 * block) {
                total += sign * (sums[Math.min(start + block, size)] - sums[start]);
                sign = -sign;
            }
            result[i] = Math.abs(total) % 10;
        }
        return result;
    }

    public static void main(String[] args) throws Exception {
        String fileContent = readText(args[0]);
        int[] digits = fileContent.chars().map(c -> c - '0').toArray();

        int[] signal = digits;
        for (int i = 0; i < 100; i++) signal = phase(signal);
        StringBuilder part1Res = new StringBuilder();
        for (int i = 0; i < 8; i++) part1Res.append(signal[i]);

        // The message is in the second half of the signal. There the pattern is only
        // zeros and then ones, so each digit is the sum of itself and all the next ones
        int offset = Integer.parseInt(fileContent.substring(0, 7));
        int totalSize = digits.length * 10000;
        String part2Res = "0";
        if (totalSize / 2 <= offset && offset < totalSize) {
            int[] tail = new int[totalSize - offset];
            for (int i = 0; i < tail.length; i++) tail[i] = digits[(totalSize - 1 - i) % digits.length];
            for (int i = 0; i < 100; i++) {
                int sum = 0;
                for (int j = 0; j < tail.length; j++) {
                    sum = (sum + tail[j]) % 10;
                    tail[j] = sum;
                }
            }
            StringBuilder message = new StringBuilder();
            for (int i = 1; i <= 8; i++) message.append(tail[tail.length - i]);
            part2Res = message.toString();
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
