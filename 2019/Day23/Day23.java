import java.nio.file.*;
import java.util.*;

public class Day23 {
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

    public static void main(String[] args) throws Exception {
        long[] program = parseProgram(readText(args[0]));

        List<Intcode> computers = new ArrayList<>();
        for (long address = 0; address < 50; address++) {
            Intcode computer = new Intcode(program);
            computer.inputs.add(address);
            computers.add(computer);
        }

        long part1Res = 0;
        long part2Res = 0;
        boolean hasNat = false, hasLastY = false;
        long natX = 0, natY = 0, lastY = 0;
        while (part2Res == 0) {
            boolean idle = true;
            for (Intcode computer : computers) {
                if (!computer.inputs.isEmpty()) idle = false;
                else computer.inputs.add(-1L);
                computer.run();
                for (int i = 0; i < computer.outputs.size(); i += 3) {
                    idle = false;
                    long destination = computer.outputs.get(i), x = computer.outputs.get(i + 1), y = computer.outputs.get(i + 2);
                    if (destination == 255) {
                        if (!hasNat) part1Res = y;
                        hasNat = true;
                        natX = x;
                        natY = y;
                    } else {
                        computers.get((int) destination).inputs.add(x);
                        computers.get((int) destination).inputs.add(y);
                    }
                }
                computer.outputs.clear();
            }

            if (idle && hasNat) {
                if (hasLastY && natY == lastY) part2Res = lastY;
                lastY = natY;
                hasLastY = true;
                computers.get(0).inputs.add(natX);
                computers.get(0).inputs.add(natY);
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
