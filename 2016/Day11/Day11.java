import java.nio.file.*;
import java.util.*;

public class Day11 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static int numFloors;

    // A pair is one number: generator floor * 4 + chip floor
    static boolean isSafe(int[] pairs) {
        boolean[] generatorFloors = new boolean[4];
        for (int pair : pairs) generatorFloors[pair / 4] = true;
        // A chip away from its generator is fried if any other generator is there
        for (int pair : pairs) {
            if (pair / 4 != pair % 4 && generatorFloors[pair % 4]) return false;
        }
        return true;
    }

    static long encode(int elevator, int[] pairs) {
        long code = elevator;
        for (int pair : pairs) code = code * 16 + pair;
        return code;
    }

    record State(int elevator, int[] pairs, int steps) {}

    static int minSteps(int[] start) {
        // Elements are interchangeable, so the state only keeps the sorted pairs of
        // floors: this is what makes the search small enough
        int[] first = start.clone();
        Arrays.sort(first);
        int[] goalPairs = new int[start.length];
        Arrays.fill(goalPairs, (numFloors - 1) * 5);
        long goal = encode(numFloors - 1, goalPairs);

        Set<Long> seen = new HashSet<>();
        seen.add(encode(0, first));
        Deque<State> queue = new ArrayDeque<>();
        queue.add(new State(0, first, 0));
        while (!queue.isEmpty()) {
            State state = queue.poll();
            if (encode(state.elevator(), state.pairs()) == goal) return state.steps();

            // Items on this floor, as {index of the pair, 0 for generator or 1 for chip}
            List<int[]> items = new ArrayList<>();
            int[] pairs = state.pairs();
            for (int i = 0; i < pairs.length; i++) {
                if (pairs[i] / 4 == state.elevator()) items.add(new int[] {i, 0});
                if (pairs[i] % 4 == state.elevator()) items.add(new int[] {i, 1});
            }

            for (int newFloor : new int[] {state.elevator() - 1, state.elevator() + 1}) {
                if (newFloor < 0 || newFloor >= numFloors) continue;
                for (int a = 0; a < items.size(); a++) {
                    for (int b = a; b < items.size(); b++) {  // a == b carries a single item
                        int[] newPairs = pairs.clone();
                        for (int[] item : List.of(items.get(a), items.get(b))) {
                            int i = item[0];
                            newPairs[i] = item[1] == 0 ? newFloor * 4 + newPairs[i] % 4 : newPairs[i] / 4 * 4 + newFloor;
                        }
                        Arrays.sort(newPairs);
                        if (isSafe(newPairs) && seen.add(encode(newFloor, newPairs))) {
                            queue.add(new State(newFloor, newPairs, state.steps() + 1));
                        }
                    }
                }
            }
        }
        return -1;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);
        numFloors = fileContent.size();

        Map<String, Integer> generators = new TreeMap<>();
        Map<String, Integer> microchips = new TreeMap<>();
        for (int floor = 0; floor < numFloors; floor++) {
            String[] words = fileContent.get(floor).split(" ");
            for (int i = 0; i < words.length; i++) {
                if (i > 0 && words[i].startsWith("generator")) generators.put(words[i - 1], floor);
                int dash = words[i].indexOf("-compatible");
                if (dash != -1) microchips.put(words[i].substring(0, dash), floor);
            }
        }

        int[] pairs = new int[generators.size() + 2];  // the last two are only for part 2
        int count = 0;
        for (String element : generators.keySet()) {
            pairs[count] = generators.get(element) * 4 + microchips.get(element);
            count += 1;
        }

        int part1Res = minSteps(Arrays.copyOf(pairs, count));
        // Part 2: two more elements, with generator and chip on the first floor
        int part2Res = minSteps(pairs);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
