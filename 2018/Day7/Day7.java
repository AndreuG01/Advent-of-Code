import java.nio.file.*;
import java.util.*;

public class Day7 {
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

    // requirements[step] = the steps that must finish before it
    static Map<Character, Set<Character>> requirements = new HashMap<>();
    static TreeSet<Character> steps = new TreeSet<>();

    static List<Character> available(Set<Character> done, Set<Character> started) {
        List<Character> result = new ArrayList<>();
        for (char step : steps) {
            if (!started.contains(step) && done.containsAll(requirements.getOrDefault(step, Set.of()))) result.add(step);
        }
        return result;
    }

    public static void main(String[] args) throws Exception {
        inputPath = args[0];
        for (String line : readLines()) {
            String[] words = line.split(" ");
            char before = words[1].charAt(0), after = words[7].charAt(0);
            requirements.computeIfAbsent(after, step -> new HashSet<>()).add(before);
            steps.add(before);
            steps.add(after);
        }

        StringBuilder order = new StringBuilder();
        Set<Character> placed = new HashSet<>();
        while (order.length() < steps.size()) {
            char next = available(placed, placed).get(0);
            order.append(next);
            placed.add(next);
        }

        // The example has fewer workers and shorter steps than the real input
        boolean example = inputPath.contains("example");
        int workers = example ? 2 : 5;
        int baseTime = example ? 0 : 60;

        Set<Character> done = new HashSet<>();
        Set<Character> started = new HashSet<>();
        Map<Character, Integer> running = new HashMap<>();  // step -> second it ends
        int second = 0;
        while (done.size() < steps.size()) {
            for (char step : available(done, started)) {
                if (running.size() < workers) {
                    running.put(step, second + baseTime + step - 'A' + 1);
                    started.add(step);
                }
            }

            // Jump to the moment the next step ends
            second = Collections.min(running.values());
            for (char step : new ArrayList<>(running.keySet())) {
                if (running.get(step) == second) {
                    running.remove(step);
                    done.add(step);
                }
            }
        }

        System.out.println("Part 1 res: " + order);
        System.out.println("Part 2 res: " + second);
    }
}
