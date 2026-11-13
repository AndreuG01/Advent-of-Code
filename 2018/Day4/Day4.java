import java.nio.file.*;
import java.util.*;

public class Day4 {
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

    static int favouriteMinute(int[] minutes) {
        int best = 0;
        for (int m = 0; m < 60; m++) {
            if (minutes[m] > minutes[best]) best = m;
        }
        return best;
    }

    public static void main(String[] args) throws Exception {
        inputPath = args[0];
        // The timestamps sort as plain text, so sorting the lines puts them in order
        List<String> lines = new ArrayList<>(readLines());
        Collections.sort(lines);

        // asleep[guard][minute] = how many days the guard slept during that minute
        Map<Integer, int[]> asleep = new TreeMap<>();
        int guard = 0;
        int fellAsleep = 0;
        for (String line : lines) {
            int minute = Integer.parseInt(line.substring(15, 17));
            if (line.contains("Guard")) {
                guard = (int) numbersIn(line.substring(18))[0];
                asleep.putIfAbsent(guard, new int[60]);
            } else if (line.contains("falls asleep")) {
                fellAsleep = minute;
            } else {
                for (int m = fellAsleep; m < minute; m++) asleep.get(guard)[m]++;
            }
        }

        // Strategy 1: the guard who sleeps the most, and their favourite minute
        // Strategy 2: the guard who sleeps the most on the same minute
        int sleepiest = 0, mostTotal = -1, steadiest = 0, mostMinute = -1;
        for (var entry : asleep.entrySet()) {
            int[] minutes = entry.getValue();
            int total = Arrays.stream(minutes).sum();
            int best = minutes[favouriteMinute(minutes)];
            if (total > mostTotal) {
                mostTotal = total;
                sleepiest = entry.getKey();
            }
            if (best > mostMinute) {
                mostMinute = best;
                steadiest = entry.getKey();
            }
        }

        System.out.println("Part 1 res: " + sleepiest * favouriteMinute(asleep.get(sleepiest)));
        System.out.println("Part 2 res: " + steadiest * favouriteMinute(asleep.get(steadiest)));
    }
}
