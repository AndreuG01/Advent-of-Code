import java.nio.file.*;
import java.util.*;

public class Day20 {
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

    record Room(int x, int y) {}

    public static void main(String[] args) throws Exception {
        inputPath = args[0];
        String fileContent = readText();

        // Walk the regex once. distances[room] = fewest doors from the start
        Map<Room, Integer> distances = new HashMap<>();
        Room room = new Room(0, 0);
        distances.put(room, 0);
        ArrayDeque<Room> positions = new ArrayDeque<>();  // where each open group started
        for (char c : fileContent.substring(1, fileContent.length() - 1).toCharArray()) {
            if (c == '(') {
                positions.push(room);
            } else if (c == ')') {
                room = positions.pop();
            } else if (c == '|') {
                room = positions.peek();
            } else {
                int doors = distances.get(room) + 1;
                int dx = c == 'E' ? 1 : c == 'W' ? -1 : 0;
                int dy = c == 'S' ? 1 : c == 'N' ? -1 : 0;
                room = new Room(room.x() + dx, room.y() + dy);
                distances.merge(room, doors, Math::min);
            }
        }

        int part1Res = Collections.max(distances.values());
        long part2Res = distances.values().stream().filter(doors -> doors >= 1000).count();

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
