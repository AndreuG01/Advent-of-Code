import java.nio.file.*;
import java.util.*;

public class Day22 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static final long PRUNE = 16777216;

    static long nextSecret(long secret) {
        secret = (secret ^ (secret * 64)) % PRUNE;
        secret = (secret ^ (secret / 32)) % PRUNE;
        secret = (secret ^ (secret * 2048)) % PRUNE;
        return secret;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        // The price is the last digit of each secret. For every buyer note the
        // price the first time each sequence of four changes appears (that is when
        // the monkey would sell), and add it to that sequence's total. Each change
        // is between -9 and 9, so a sequence fits in a number in base 19.
        int sequences = 19 * 19 * 19 * 19;
        int[] bananas = new int[sequences];
        int[] seen = new int[sequences];
        Arrays.fill(seen, -1);

        long part1Res = 0;
        for (int buyer = 0; buyer < fileContent.size(); buyer++) {
            long secret = Long.parseLong(fileContent.get(buyer));
            int sequence = 0;
            for (int i = 1; i <= 2000; i++) {
                long next = nextSecret(secret);
                int change = (int) (next % 10 - secret % 10);
                sequence = (sequence * 19 + change + 9) % sequences;
                secret = next;
                if (i >= 4 && seen[sequence] != buyer) {
                    seen[sequence] = buyer;
                    bananas[sequence] += secret % 10;
                }
            }
            part1Res += secret;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + Arrays.stream(bananas).max().getAsInt());
    }
}
