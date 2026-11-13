import java.nio.file.*;
import java.util.*;

public class Day9 {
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

    static void rotateRight(ArrayDeque<Integer> circle, int times) {
        for (int i = 0; i < times; i++) circle.addFirst(circle.removeLast());
    }

    static void rotateLeft(ArrayDeque<Integer> circle, int times) {
        for (int i = 0; i < times; i++) circle.addLast(circle.removeFirst());
    }

    static long highScore(int numPlayers, int lastMarble) {
        // The current marble is always at the right end of the deque
        ArrayDeque<Integer> circle = new ArrayDeque<>(List.of(0));
        long[] scores = new long[numPlayers];
        for (int marble = 1; marble <= lastMarble; marble++) {
            if (marble % 23 == 0) {
                rotateRight(circle, 7);
                scores[marble % numPlayers] += marble + circle.removeLast();
                rotateLeft(circle, 1);
            } else {
                rotateLeft(circle, 1);
                circle.addLast(marble);
            }
        }
        return Arrays.stream(scores).max().getAsLong();
    }

    public static void main(String[] args) throws Exception {
        inputPath = args[0];
        // e.g. "10 players; last marble is worth 1618 points"
        long[] numbers = numbersIn(readText());
        int numPlayers = (int) numbers[0], lastMarble = (int) numbers[1];

        System.out.println("Part 1 res: " + highScore(numPlayers, lastMarble));
        System.out.println("Part 2 res: " + highScore(numPlayers, lastMarble * 100));
    }
}
