import java.nio.file.*;
import java.util.*;

public class Day18 {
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

    static int height, width;

    static List<String> nextMinute(List<String> area) {
        List<String> newArea = new ArrayList<>();
        for (int y = 0; y < height; y++) {
            StringBuilder row = new StringBuilder();
            for (int x = 0; x < width; x++) {
                int trees = 0, yards = 0;
                for (int j = Math.max(y - 1, 0); j < Math.min(y + 2, height); j++) {
                    for (int i = Math.max(x - 1, 0); i < Math.min(x + 2, width); i++) {
                        if (i == x && j == y) continue;
                        if (area.get(j).charAt(i) == '|') trees++;
                        if (area.get(j).charAt(i) == '#') yards++;
                    }
                }
                char acre = area.get(y).charAt(x);
                if (acre == '.' && trees >= 3) {
                    acre = '|';
                } else if (acre == '|' && yards >= 3) {
                    acre = '#';
                } else if (acre == '#' && !(yards >= 1 && trees >= 1)) {
                    acre = '.';
                }
                row.append(acre);
            }
            newArea.add(row.toString());
        }
        return newArea;
    }

    static long resourceValue(List<String> area) {
        String text = String.join("", area);
        return text.chars().filter(acre -> acre == '|').count() * text.chars().filter(acre -> acre == '#').count();
    }

    public static void main(String[] args) throws Exception {
        inputPath = args[0];
        List<String> area = readLines();
        height = area.size();
        width = area.get(0).length();

        final int MINUTES = 1000000000;

        // The area ends up repeating, so the far future is somewhere in the loop
        Map<List<String>, Integer> seen = new HashMap<>();
        List<List<String>> history = new ArrayList<>();
        int minute = 0;
        while (!seen.containsKey(area)) {
            seen.put(area, minute);
            history.add(area);
            area = nextMinute(area);
            minute++;
        }

        int loopStart = seen.get(area);
        int loopLength = minute - loopStart;

        System.out.println("Part 1 res: " + resourceValue(history.get(10)));
        System.out.println("Part 2 res: " + resourceValue(history.get(loopStart + (MINUTES - loopStart) % loopLength)));
    }
}
