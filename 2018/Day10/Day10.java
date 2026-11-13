import java.nio.file.*;
import java.util.*;

public class Day10 {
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

    // Each letter is 6 wide and 10 tall, one row after the other
    static final Map<String, String> FONT = Map.ofEntries(
        Map.entry("..##.. .#..#. #....# #....# #....# ###### #....# #....# #....# #....#", "A"),
        Map.entry("#####. #....# #....# #....# #####. #....# #....# #....# #....# #####.", "B"),
        Map.entry(".####. #....# #..... #..... #..... #..... #..... #..... #....# .####.", "C"),
        Map.entry("###### #..... #..... #..... #####. #..... #..... #..... #..... ######", "E"),
        Map.entry("###### #..... #..... #..... #####. #..... #..... #..... #..... #.....", "F"),
        Map.entry(".####. #....# #..... #..... #..... #..### #....# #....# #...## .###.#", "G"),
        Map.entry("#....# #....# #....# #....# ###### #....# #....# #....# #....# #....#", "H"),
        Map.entry("...### ....#. ....#. ....#. ....#. ....#. ....#. #...#. #...#. .###..", "J"),
        Map.entry("#....# #...#. #..#.. #.#... ##.... ##.... #.#... #..#.. #...#. #....#", "K"),
        Map.entry("#..... #..... #..... #..... #..... #..... #..... #..... #..... ######", "L"),
        Map.entry("#....# ##...# ##...# #.#..# #.#..# #..#.# #..#.# #...## #...## #....#", "N"),
        Map.entry("#####. #....# #....# #....# #####. #..... #..... #..... #..... #.....", "P"),
        Map.entry("#####. #....# #....# #....# #####. #..#.. #...#. #...#. #....# #....#", "R"),
        Map.entry("#....# #....# .#..#. .#..#. ..##.. ..##.. .#..#. .#..#. #....# #....#", "X"),
        Map.entry("###### .....# .....# ....#. ...#.. ..#... .#.... #..... #..... ######", "Z")
    );

    static List<long[]> points = new ArrayList<>();

    static long heightAt(long second) {
        long low = Long.MAX_VALUE, high = Long.MIN_VALUE;
        for (long[] point : points) {
            long y = point[1] + point[3] * second;
            low = Math.min(low, y);
            high = Math.max(high, y);
        }
        return high - low;
    }

    public static void main(String[] args) throws Exception {
        inputPath = args[0];
        // e.g. "position=< 9,  1> velocity=< 0,  2>"
        for (String line : readLines()) points.add(numbersIn(line));

        // The points come together and then spread again: the message is at the smallest height
        long second = 0;
        while (heightAt(second + 1) < heightAt(second)) second++;

        Set<String> stars = new HashSet<>();
        long minX = Long.MAX_VALUE, maxX = Long.MIN_VALUE, minY = Long.MAX_VALUE, maxY = Long.MIN_VALUE;
        for (long[] point : points) {
            long x = point[0] + point[2] * second, y = point[1] + point[3] * second;
            stars.add(x + "," + y);
            minX = Math.min(minX, x);
            maxX = Math.max(maxX, x);
            minY = Math.min(minY, y);
            maxY = Math.max(maxY, y);
        }

        // Letters are 6 wide with 2 columns between them
        StringBuilder message = new StringBuilder();
        for (long left = minX; left <= maxX; left += 8) {
            List<String> rows = new ArrayList<>();
            for (long y = minY; y <= maxY; y++) {
                StringBuilder row = new StringBuilder();
                for (long x = left; x < left + 6; x++) row.append(stars.contains(x + "," + y) ? '#' : '.');
                rows.add(row.toString());
            }
            message.append(FONT.getOrDefault(String.join(" ", rows), "?"));
        }

        System.out.println("Part 1 res: " + message);
        System.out.println("Part 2 res: " + second);
    }
}
