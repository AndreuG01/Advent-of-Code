import java.nio.file.*;
import java.util.*;

public class Day8 {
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

    static long[] numbers;
    static int pos = 0;

    // Returns (sum of the metadata, value of the node) and leaves pos after the node
    static long[] readNode() {
        int numChildren = (int) numbers[pos], numMetadata = (int) numbers[pos + 1];
        pos += 2;

        long metadataSum = 0;
        long[] childValues = new long[numChildren];
        for (int i = 0; i < numChildren; i++) {
            long[] child = readNode();
            metadataSum += child[0];
            childValues[i] = child[1];
        }

        long value = 0;
        for (int i = 0; i < numMetadata; i++) {
            long m = numbers[pos + i];
            metadataSum += m;
            if (numChildren == 0) {
                value += m;
            } else if (1 <= m && m <= numChildren) {
                // Metadata entries are 1-based indexes; the ones out of range count as 0
                value += childValues[(int) m - 1];
            }
        }
        pos += numMetadata;

        return new long[] {metadataSum, value};
    }

    public static void main(String[] args) throws Exception {
        inputPath = args[0];
        numbers = numbersIn(readText());

        long[] root = readNode();

        System.out.println("Part 1 res: " + root[0]);
        System.out.println("Part 2 res: " + root[1]);
    }
}
