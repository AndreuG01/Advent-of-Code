import java.nio.file.*;
import java.util.*;

public class Day16 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static byte[] dragon(String start, int length) {
        // 0 and 1 as numbers: flipping is 1 - bit
        byte[] data = new byte[length * 2 + start.length() + 1];
        int size = start.length();
        for (int i = 0; i < size; i++) data[i] = (byte) (start.charAt(i) - '0');
        while (size < length) {
            data[size] = 0;
            for (int i = 0; i < size; i++) data[size + 1 + i] = (byte) (1 - data[size - 1 - i]);
            size = size * 2 + 1;
        }
        return Arrays.copyOf(data, length);
    }

    static String checksum(byte[] data) {
        // Each round halves the length until it's odd, so a checksum character comes
        // from a chunk of size 2^rounds: it's 1 when the chunk has an even number of 1s
        int chunk = 1;
        while ((data.length / chunk) % 2 == 0) chunk *= 2;

        StringBuilder res = new StringBuilder();
        for (int start = 0; start < data.length; start += chunk) {
            int ones = 0;
            for (int i = start; i < start + chunk; i++) ones += data[i];
            res.append(ones % 2 == 0 ? '1' : '0');
        }
        return res.toString();
    }

    public static void main(String[] args) throws Exception {
        String fileContent = readText(args[0]);

        // The example fills a smaller disk
        int disk = args[0].contains("example") ? 20 : 272;

        System.out.println("Part 1 res: " + checksum(dragon(fileContent, disk)));
        System.out.println("Part 2 res: " + checksum(dragon(fileContent, 35651584)));
    }
}
