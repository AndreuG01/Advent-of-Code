import java.nio.file.*;
import java.util.*;

public class Day17 {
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

    static List<String> view = new ArrayList<>();

    static boolean isScaffold(int x, int y) {
        return 0 <= y && y < view.size() && 0 <= x && x < view.get(y).length() && view.get(y).charAt(x) != '.';
    }

    static List<String> findPath() {
        // Walk straight for as long as possible, then turn to the only way left
        int x = 0, y = 0;
        for (int row = 0; row < view.size(); row++) {
            for (int column = 0; column < view.get(row).length(); column++) {
                if (view.get(row).charAt(column) == '^') {
                    x = column;
                    y = row;
                }
            }
        }
        int dx = 0, dy = -1;
        List<String> path = new ArrayList<>();
        while (true) {
            // y grows downwards
            int leftX = dy, leftY = -dx;
            int rightX = -dy, rightY = dx;
            char turn;
            if (isScaffold(x + leftX, y + leftY)) {
                turn = 'L';
                dx = leftX;
                dy = leftY;
            } else if (isScaffold(x + rightX, y + rightY)) {
                turn = 'R';
                dx = rightX;
                dy = rightY;
            } else {
                return path;
            }
            int steps = 0;
            while (isScaffold(x + dx, y + dy)) {
                x += dx;
                y += dy;
                steps++;
            }
            path.add(turn + "," + steps);
        }
    }

    static boolean compress(List<String> path, int position, List<String> routine, List<List<String>> functions) {
        // Tries every way of splitting the path in at most 3 functions of 20 characters
        if (position == path.size()) return true;
        if (routine.size() == 10) return false;
        String names = "ABC";
        for (int i = 0; i < functions.size(); i++) {
            List<String> function = functions.get(i);
            int end = position + function.size();
            if (end <= path.size() && path.subList(position, end).equals(function)) {
                routine.add(names.substring(i, i + 1));
                if (compress(path, end, routine, functions)) return true;
                routine.remove(routine.size() - 1);
            }
        }
        if (functions.size() < 3) {
            for (int end = position + 1; end <= path.size(); end++) {
                List<String> function = new ArrayList<>(path.subList(position, end));
                if (String.join(",", function).length() > 20) break;
                routine.add(names.substring(functions.size(), functions.size() + 1));
                functions.add(function);
                if (compress(path, end, routine, functions)) return true;
                functions.remove(functions.size() - 1);
                routine.remove(routine.size() - 1);
            }
        }
        return false;
    }

    public static void main(String[] args) throws Exception {
        long[] program = parseProgram(readText(args[0]));

        Intcode camera = new Intcode(program);
        camera.run();
        StringBuilder text = new StringBuilder();
        for (long value : camera.outputs) text.append((char) value);
        view = text.toString().strip().lines().toList();

        int part1Res = 0;
        for (int y = 0; y < view.size(); y++) {
            for (int x = 0; x < view.get(y).length(); x++) {
                if (isScaffold(x, y) && isScaffold(x + 1, y) && isScaffold(x - 1, y) && isScaffold(x, y + 1) && isScaffold(x, y - 1)) {
                    part1Res += x * y;
                }
            }
        }

        List<String> routine = new ArrayList<>();
        List<List<String>> functions = new ArrayList<>();
        compress(findPath(), 0, routine, functions);
        StringBuilder commands = new StringBuilder(String.join(",", routine) + "\n");
        for (List<String> function : functions) commands.append(String.join(",", function)).append("\n");
        commands.append("n\n");

        Intcode robot = new Intcode(program);
        robot.memory[0] = 2;
        commands.chars().forEach(c -> robot.inputs.add((long) c));
        robot.run();
        long part2Res = robot.lastOutput();

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
