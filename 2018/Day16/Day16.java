import java.nio.file.*;
import java.util.*;

public class Day16 {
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

    static long operate(String name, long[] r, long a, long b) {
        int ra = (int) a, rb = (int) b;
        switch (name) {
            case "addr": return r[ra] + r[rb];
            case "addi": return r[ra] + b;
            case "mulr": return r[ra] * r[rb];
            case "muli": return r[ra] * b;
            case "banr": return r[ra] & r[rb];
            case "bani": return r[ra] & b;
            case "borr": return r[ra] | r[rb];
            case "bori": return r[ra] | b;
            case "setr": return r[ra];
            case "seti": return a;
            case "gtir": return a > r[rb] ? 1 : 0;
            case "gtri": return r[ra] > b ? 1 : 0;
            case "gtrr": return r[ra] > r[rb] ? 1 : 0;
            case "eqir": return a == r[rb] ? 1 : 0;
            case "eqri": return r[ra] == b ? 1 : 0;
            default: return r[ra] == r[rb] ? 1 : 0;  // eqrr
        }
    }

    static final List<String> NAMES = List.of("addr", "addi", "mulr", "muli", "banr", "bani", "borr", "bori",
                                              "setr", "seti", "gtir", "gtri", "gtrr", "eqir", "eqri", "eqrr");

    static long[] run(String name, long[] registers, long a, long b, long c) {
        long[] result = registers.clone();
        result[(int) c] = operate(name, registers, a, b);
        return result;
    }

    public static void main(String[] args) throws Exception {
        inputPath = args[0];
        String fileContent = readText();

        // The samples and the test program are separated by a few empty lines
        String[] parts = fileContent.split("\n\n\n\n");
        String[] samples = parts[0].split("\n\n");

        // possible[opcode] = the operations that fit every sample seen with that opcode
        int part1Res = 0;
        Map<Integer, Set<String>> possible = new TreeMap<>();
        for (String sample : samples) {
            long[] numbers = numbersIn(sample);
            long[] before = Arrays.copyOfRange(numbers, 0, 4);
            long[] after = Arrays.copyOfRange(numbers, 8, 12);
            int opcode = (int) numbers[4];
            long a = numbers[5], b = numbers[6], c = numbers[7];

            Set<String> matching = new HashSet<>();
            for (String name : NAMES) {
                if (Arrays.equals(run(name, before, a, b, c), after)) matching.add(name);
            }
            if (matching.size() >= 3) part1Res++;
            possible.computeIfAbsent(opcode, op -> new HashSet<>(NAMES)).retainAll(matching);
        }

        // An opcode with a single option takes that option away from the others
        Map<Integer, String> opcodes = new HashMap<>();
        while (true) {
            Integer single = null;
            for (var entry : possible.entrySet()) {
                if (entry.getValue().size() == 1) single = entry.getKey();
            }
            if (single == null) break;
            String name = possible.remove(single).iterator().next();
            opcodes.put(single, name);
            for (Set<String> names : possible.values()) names.remove(name);
        }

        long[] registers = new long[4];
        if (parts.length > 1) {
            for (String line : parts[1].split("\n")) {
                long[] numbers = numbersIn(line);
                registers = run(opcodes.get((int) numbers[0]), registers, numbers[1], numbers[2], numbers[3]);
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + registers[0]);
    }
}
