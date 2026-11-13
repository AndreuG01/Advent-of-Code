import java.nio.file.*;
import java.util.*;

public class Day12 {
    static final Map<Character, int[]> MOVES = Map.of('N', new int[]{0, 1}, 'S', new int[]{0, -1}, 'E', new int[]{1, 0}, 'W', new int[]{-1, 0});

    static int[] turnRight(int[] point, int degrees) {
        int x = point[0], y = point[1];
        for (int i = 0; i < degrees / 90; i++) {
            int oldX = x;
            x = y;
            y = -oldX;
        }
        return new int[]{x, y};
    }

    public static void main(String[] args) throws Exception {
        String[] instructions = Files.readString(Path.of(args[0])).strip().split("\n");

        // Part 1: direction is where the ship is facing
        int x = 0, y = 0;
        int[] direction = {1, 0};
        for (String instruction : instructions) {
            char action = instruction.charAt(0);
            int value = Integer.parseInt(instruction.substring(1));
            if (MOVES.containsKey(action)) {
                x += MOVES.get(action)[0] * value;
                y += MOVES.get(action)[1] * value;
            } else if (action == 'F') {
                x += direction[0] * value;
                y += direction[1] * value;
            } else {
                direction = turnRight(direction, action == 'R' ? value : 360 - value);
            }
        }
        int part1Res = Math.abs(x) + Math.abs(y);

        // Part 2: the same, but N, S, E and W move the waypoint
        x = 0;
        y = 0;
        int[] waypoint = {10, 1};
        for (String instruction : instructions) {
            char action = instruction.charAt(0);
            int value = Integer.parseInt(instruction.substring(1));
            if (MOVES.containsKey(action)) {
                waypoint[0] += MOVES.get(action)[0] * value;
                waypoint[1] += MOVES.get(action)[1] * value;
            } else if (action == 'F') {
                x += waypoint[0] * value;
                y += waypoint[1] * value;
            } else {
                waypoint = turnRight(waypoint, action == 'R' ? value : 360 - value);
            }
        }
        int part2Res = Math.abs(x) + Math.abs(y);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
