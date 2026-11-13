import java.nio.file.*;
import java.util.*;

public class Day7 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static long[] parseProgram(String text) {
        return Arrays.stream(text.split(",")).mapToLong(Long::parseLong).toArray();
    }

    static class Intcode {
        long[] memory;
        long ip = 0;
        long base = 0;
        ArrayDeque<Long> inputs = new ArrayDeque<>();
        List<Long> outputs = new ArrayList<>();
        boolean halted = false;

        Intcode(long[] program) {
            memory = program.clone();
        }

        long get(long address) {
            return address < memory.length ? memory[(int) address] : 0;
        }

        void set(long address, long value) {
            if (address >= memory.length) memory = Arrays.copyOf(memory, (int) address + 1);
            memory[(int) address] = value;
        }

        long address(int offset) {
            // The digits above the opcode give the mode of each parameter
            long[] powers = {1, 10, 100, 1000, 10000};
            long mode = get(ip) / powers[offset + 1] % 10;
            if (mode == 0) return get(ip + offset);
            if (mode == 1) return ip + offset;
            return base + get(ip + offset);
        }

        long lastOutput() {
            return outputs.get(outputs.size() - 1);
        }

        void run() {
            // Runs until the program halts, or until it needs an input it doesn't have
            while (true) {
                long opcode = get(ip) % 100;
                if (opcode == 99) {
                    halted = true;
                    return;
                }
                if (opcode == 3 && inputs.isEmpty()) return;
                if (opcode == 1 || opcode == 2 || opcode == 7 || opcode == 8) {
                    long a = get(address(1));
                    long b = get(address(2));
                    long value;
                    if (opcode == 1) value = a + b;
                    else if (opcode == 2) value = a * b;
                    else if (opcode == 7) value = a < b ? 1 : 0;
                    else value = a == b ? 1 : 0;
                    set(address(3), value);
                    ip += 4;
                } else if (opcode == 3) {
                    set(address(1), inputs.pollFirst());
                    ip += 2;
                } else if (opcode == 4) {
                    outputs.add(get(address(1)));
                    ip += 2;
                } else if (opcode == 5 || opcode == 6) {
                    boolean condition = get(address(1)) != 0;
                    if (condition == (opcode == 5)) ip = get(address(2));
                    else ip += 3;
                } else if (opcode == 9) {
                    base += get(address(1));
                    ip += 2;
                }
            }
        }
    }

    static List<List<Long>> permutations(List<Long> items) {
        if (items.size() <= 1) return List.of(items);
        List<List<Long>> result = new ArrayList<>();
        for (int i = 0; i < items.size(); i++) {
            List<Long> rest = new ArrayList<>(items);
            Long first = rest.remove(i);
            for (List<Long> order : permutations(rest)) {
                List<Long> phases = new ArrayList<>();
                phases.add(first);
                phases.addAll(order);
                result.add(phases);
            }
        }
        return result;
    }

    static long amplify(long[] program, List<Long> phases) {
        List<Intcode> amplifiers = new ArrayList<>();
        for (long phase : phases) {
            Intcode amplifier = new Intcode(program);
            amplifier.inputs.add(phase);
            amplifiers.add(amplifier);
        }

        // With phases 5 to 9 the last output goes back to the first amplifier
        // until they halt. With 0 to 4 they halt on the first round
        long signal = 0;
        while (!amplifiers.get(amplifiers.size() - 1).halted) {
            for (Intcode amplifier : amplifiers) {
                amplifier.inputs.add(signal);
                amplifier.run();
                signal = amplifier.lastOutput();
            }
        }
        return signal;
    }

    static long bestSignal(long[] program, List<Long> phases) {
        long best = 0;
        for (List<Long> order : permutations(phases)) best = Math.max(best, amplify(program, order));
        return best;
    }

    public static void main(String[] args) throws Exception {
        long[] program = parseProgram(readText(args[0]));

        System.out.println("Part 1 res: " + bestSignal(program, List.of(0L, 1L, 2L, 3L, 4L)));
        System.out.println("Part 2 res: " + bestSignal(program, List.of(5L, 6L, 7L, 8L, 9L)));
    }
}
