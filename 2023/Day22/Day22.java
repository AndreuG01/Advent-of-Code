import java.nio.file.*;
import java.util.*;

public class Day22 {
    record Column(int x, int y) {}

    public static void main(String[] args) throws Exception {
        List<String> fileContent = Files.readString(Path.of(args[0])).strip().lines().toList();

        List<int[]> bricks = new ArrayList<>();
        for (String line : fileContent) {
            String[] nums = line.split("[,~]");
            int[] brick = new int[6];
            for (int i = 0; i < 6; i++) brick[i] = Integer.parseInt(nums[i]);
            bricks.add(brick);
        }

        // Lowest bricks first, so each one falls onto bricks that have already settled
        bricks.sort(Comparator.comparingInt(brick -> Math.min(brick[2], brick[5])));

        // (x, y) -> {height of the highest cube, brick it belongs to}
        Map<Column, int[]> heights = new HashMap<>();
        List<Set<Integer>> supportedBy = new ArrayList<>();  // supportedBy[i] = bricks that hold brick i
        List<List<Integer>> supports = new ArrayList<>();  // supports[i] = bricks that brick i holds
        for (int i = 0; i < bricks.size(); i++) {
            supportedBy.add(new HashSet<>());
            supports.add(new ArrayList<>());
        }

        for (int i = 0; i < bricks.size(); i++) {
            int[] brick = bricks.get(i);
            List<Column> columns = new ArrayList<>();
            for (int x = Math.min(brick[0], brick[3]); x <= Math.max(brick[0], brick[3]); x++) {
                for (int y = Math.min(brick[1], brick[4]); y <= Math.max(brick[1], brick[4]); y++) {
                    columns.add(new Column(x, y));
                }
            }

            int floor = 0;
            for (Column column : columns) {
                if (heights.containsKey(column)) floor = Math.max(floor, heights.get(column)[0]);
            }

            for (Column column : columns) {
                int[] entry = heights.get(column);
                if (entry != null && entry[0] == floor) supportedBy.get(i).add(entry[1]);
            }
            for (int below : supportedBy.get(i)) supports.get(below).add(i);

            int top = floor + Math.abs(brick[5] - brick[2]) + 1;
            for (Column column : columns) heights.put(column, new int[]{top, i});
        }

        long part1Res = 0;
        long part2Res = 0;

        // A brick is safe if everything it holds has another support
        for (int i = 0; i < bricks.size(); i++) {
            boolean safe = true;
            for (int brick : supports.get(i)) {
                if (supportedBy.get(brick).size() <= 1) safe = false;
            }
            if (safe) part1Res++;
        }

        // Part 2: bricks are in falling order, so one pass finds everything that falls
        for (int i = 0; i < bricks.size(); i++) {
            Set<Integer> fallen = new HashSet<>(List.of(i));
            for (int j = i + 1; j < bricks.size(); j++) {
                if (!supportedBy.get(j).isEmpty() && fallen.containsAll(supportedBy.get(j))) fallen.add(j);
            }
            part2Res += fallen.size() - 1;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
