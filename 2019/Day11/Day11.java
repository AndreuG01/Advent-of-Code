import java.nio.file.*;
import java.util.*;

public class Day11 {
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

    static final Map<String, Character> FONT = new HashMap<>();
    static {
        String[] shapes = {
            ".##.#..##..######..##..#", "###.#..####.#..##..####.", ".##.#..##...#...#..#.##.",
            "#####...###.#...#...####", "#####...###.#...#...#...", ".##.#..##...#.###..#.###",
            "#..##..######..##..##..#", ".###..#...#...#...#..###", "..##...#...#...##..#.##.",
            "#..##.#.##..#.#.#.#.#..#", "#...#...#...#...#...####", ".##.#..##..##..##..#.##.",
            "###.#..##..####.#...#...", "###.#..##..####.#.#.#..#", ".####...#....##....####.",
            "#..##..##..##..##..#.##.", "#...#....#.#..#...#...#.", "####...#..#..#..#...####",
        };
        String letters = "ABCEFGHIJKLOPRSUYZ";
        for (int i = 0; i < shapes.length; i++) FONT.put(shapes[i], letters.charAt(i));
    }

    static String readLetters(List<String> image) {
        // Letters are 4 wide and 6 tall, with 1 empty column between them
        StringBuilder letters = new StringBuilder();
        for (int start = 0; start < image.get(0).length(); start += 5) {
            StringBuilder shape = new StringBuilder();
            for (String row : image) {
                for (int column = start; column < start + 4; column++) {
                    shape.append(column < row.length() ? row.charAt(column) : '.');
                }
            }
            if (shape.indexOf("#") >= 0) letters.append(FONT.getOrDefault(shape.toString(), '?'));
        }
        return letters.toString();
    }

    record Point(int x, int y) {}

    static Map<Point, Long> paint(long[] program, long startColour) {
        Intcode robot = new Intcode(program);
        Map<Point, Long> panels = new HashMap<>();
        panels.put(new Point(0, 0), startColour);
        int x = 0, y = 0;
        int dx = 0, dy = -1;
        while (!robot.halted) {
            robot.inputs.add(panels.getOrDefault(new Point(x, y), 0L));
            robot.run();
            long colour = robot.outputs.get(robot.outputs.size() - 2);
            long turn = robot.lastOutput();
            panels.put(new Point(x, y), colour);
            // y grows downwards
            int oldDx = dx;
            if (turn == 1) {
                dx = -dy;
                dy = oldDx;
            } else {
                dx = dy;
                dy = -oldDx;
            }
            x += dx;
            y += dy;
        }
        return panels;
    }

    public static void main(String[] args) throws Exception {
        long[] program = parseProgram(readText(args[0]));

        int part1Res = paint(program, 0).size();

        Map<Point, Long> panels = paint(program, 1);
        int minX = Integer.MAX_VALUE, minY = Integer.MAX_VALUE, maxX = Integer.MIN_VALUE;
        for (Map.Entry<Point, Long> panel : panels.entrySet()) {
            if (panel.getValue() != 1) continue;
            minX = Math.min(minX, panel.getKey().x);
            minY = Math.min(minY, panel.getKey().y);
            maxX = Math.max(maxX, panel.getKey().x);
        }
        List<String> image = new ArrayList<>();
        for (int y = minY; y < minY + 6; y++) {
            StringBuilder row = new StringBuilder();
            for (int x = minX; x <= maxX; x++) row.append(panels.getOrDefault(new Point(x, y), 0L) == 1 ? '#' : '.');
            image.add(row.toString());
        }
        String part2Res = readLetters(image);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
