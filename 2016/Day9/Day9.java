import java.nio.file.*;
import java.util.*;

public class Day9 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static long decompressedLength(String text, boolean recursive) {
        // Only the length is needed: the decompressed text itself would be too big
        long length = 0;
        int i = 0;
        while (i < text.length()) {
            if (text.charAt(i) == '(') {
                int end = text.indexOf(')', i);
                String[] marker = text.substring(i + 1, end).split("x");
                int count = Integer.parseInt(marker[0]), times = Integer.parseInt(marker[1]);
                String data = text.substring(end + 1, end + 1 + count);
                length += times * (recursive ? decompressedLength(data, true) : count);
                i = end + 1 + count;
            } else {
                length += 1;
                i += 1;
            }
        }
        return length;
    }

    public static void main(String[] args) throws Exception {
        String text = readText(args[0]).replaceAll("\\s", "");  // whitespace is ignored

        System.out.println("Part 1 res: " + decompressedLength(text, false));
        System.out.println("Part 2 res: " + decompressedLength(text, true));
    }
}
