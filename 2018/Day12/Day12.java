import java.nio.file.*;
import java.util.*;

public class Day12 {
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

    static Set<String> rules = new HashSet<>();

    static TreeSet<Long> nextGeneration(TreeSet<Long> pots) {
        TreeSet<Long> newPots = new TreeSet<>();
        for (long pot = pots.first() - 2; pot <= pots.last() + 2; pot++) {
            StringBuilder pattern = new StringBuilder();
            for (long i = -2; i <= 2; i++) pattern.append(pots.contains(pot + i) ? '#' : '.');
            if (rules.contains(pattern.toString())) newPots.add(pot);
        }
        return newPots;
    }

    // The plants without their position
    static List<Long> shape(TreeSet<Long> pots) {
        List<Long> result = new ArrayList<>();
        for (long pot : pots) result.add(pot - pots.first());
        return result;
    }

    public static void main(String[] args) throws Exception {
        inputPath = args[0];
        List<String> lines = readLines();
        String initial = lines.get(0).split(": ")[1];

        // Only the rules that grow a plant matter
        for (String line : lines.subList(2, lines.size())) {
            String[] parts = line.split(" => ");
            if (parts[1].equals("#")) rules.add(parts[0]);
        }

        TreeSet<Long> pots = new TreeSet<>();
        for (int i = 0; i < initial.length(); i++) {
            if (initial.charAt(i) == '#') pots.add((long) i);
        }
        final long GENERATIONS = 50000000000L;

        long part1Res = 0, part2Res = 0;
        long generation = 0;
        while (true) {
            TreeSet<Long> newPots = nextGeneration(pots);
            generation++;

            long total = 0;
            for (long pot : newPots) total += pot;
            if (generation == 20) part1Res = total;

            // Once the shape stops changing it only slides sideways every generation
            if (generation > 20 && shape(newPots).equals(shape(pots))) {
                long shift = newPots.first() - pots.first();
                part2Res = total + (GENERATIONS - generation) * shift * newPots.size();
                break;
            }
            pots = newPots;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
