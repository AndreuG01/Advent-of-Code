import java.nio.file.*;
import java.util.*;

public class Day15 {
    static int[] numbers;

    static int numberSpoken(int turns) {
        // lastTurn[n] = the last turn n was spoken, without the most recent number.
        // A number can't be higher than the turns, so an array is faster than a map
        int[] lastTurn = new int[Math.max(turns, Arrays.stream(numbers).max().getAsInt() + 1)];
        for (int i = 0; i + 1 < numbers.length; i++) lastTurn[numbers[i]] = i + 1;
        int last = numbers[numbers.length - 1];
        for (int turn = numbers.length; turn < turns; turn++) {
            int spoken = lastTurn[last] != 0 ? turn - lastTurn[last] : 0;
            lastTurn[last] = turn;
            last = spoken;
        }
        return last;
    }

    public static void main(String[] args) throws Exception {
        numbers = Arrays.stream(Files.readString(Path.of(args[0])).strip().split(",")).mapToInt(Integer::parseInt).toArray();

        System.out.println("Part 1 res: " + numberSpoken(2020));
        System.out.println("Part 2 res: " + numberSpoken(30000000));
    }
}
