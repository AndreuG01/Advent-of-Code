import java.nio.file.*;
import java.util.*;

public class Day15 {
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

    record Point(int x, int y) {}

    static final int[] DX = {0, 0, 0, -1, 1};
    static final int[] DY = {0, -1, 1, 0, 0};
    static final int[] OPPOSITE = {0, 2, 1, 4, 3};

    static Intcode droid;
    static Set<Point> openCells = new HashSet<>(Set.of(new Point(0, 0)));
    static Point oxygen;

    static long send(int command) {
        droid.inputs.add((long) command);
        droid.run();
        return droid.lastOutput();
    }

    static void explore(int x, int y) {
        // Depth first, walking back after every open cell, to know the whole map
        for (int command = 1; command <= 4; command++) {
            Point cell = new Point(x + DX[command], y + DY[command]);
            if (openCells.contains(cell)) continue;
            long status = send(command);
            if (status == 0) continue;
            openCells.add(cell);
            if (status == 2) oxygen = cell;
            explore(cell.x, cell.y);
            send(OPPOSITE[command]);
        }
    }

    static Map<Point, Integer> distancesFrom(Point start) {
        Map<Point, Integer> distances = new HashMap<>();
        distances.put(start, 0);
        ArrayDeque<Point> queue = new ArrayDeque<>(List.of(start));
        while (!queue.isEmpty()) {
            Point current = queue.pollFirst();
            for (int command = 1; command <= 4; command++) {
                Point cell = new Point(current.x + DX[command], current.y + DY[command]);
                if (openCells.contains(cell) && !distances.containsKey(cell)) {
                    distances.put(cell, distances.get(current) + 1);
                    queue.addLast(cell);
                }
            }
        }
        return distances;
    }

    public static void main(String[] args) throws Exception {
        droid = new Intcode(parseProgram(readText(args[0])));

        explore(0, 0);
        int part1Res = distancesFrom(new Point(0, 0)).get(oxygen);
        int part2Res = Collections.max(distancesFrom(oxygen).values());

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
