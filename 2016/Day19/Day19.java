import java.nio.file.*;
import java.util.*;

public class Day19 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static int stealFromNext(int numElves) {
        ArrayDeque<Integer> elves = new ArrayDeque<>();
        for (int i = 1; i <= numElves; i++) elves.add(i);
        while (elves.size() > 1) {
            elves.add(elves.poll());  // the current elf goes to the back
            elves.poll();  // and the next one leaves
        }
        return elves.peek();
    }

    static int stealFromAcross(int numElves) {
        // Two halves: the current elf is the front of left, the one across is the
        // front of right. Removing from a deque's middle would be far too slow
        ArrayDeque<Integer> left = new ArrayDeque<>();
        ArrayDeque<Integer> right = new ArrayDeque<>();
        for (int i = 1; i <= numElves / 2; i++) left.add(i);
        for (int i = numElves / 2 + 1; i <= numElves; i++) right.add(i);
        while (!left.isEmpty()) {
            right.poll();
            right.add(left.poll());
            // The current elf moved to the other side: balance the halves again
            if (right.size() > left.size() + 1) left.add(right.poll());
        }
        return right.peek();
    }

    public static void main(String[] args) throws Exception {
        int numElves = Integer.parseInt(readText(args[0]));

        System.out.println("Part 1 res: " + stealFromNext(numElves));
        System.out.println("Part 2 res: " + stealFromAcross(numElves));
    }
}
