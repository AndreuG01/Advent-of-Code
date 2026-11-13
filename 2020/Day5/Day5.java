import java.nio.file.*;
import java.util.*;

public class Day5 {
    static int seatId(String boardingPass) {
        // Each letter halves the range, so the pass is just a binary number
        // and row * 8 + column is that same number
        int res = 0;
        for (char c : boardingPass.toCharArray()) res = res * 2 + (c == 'B' || c == 'R' ? 1 : 0);
        return res;
    }

    public static void main(String[] args) throws Exception {
        TreeSet<Integer> seats = new TreeSet<>();
        for (String line : Files.readString(Path.of(args[0])).strip().split("\n")) seats.add(seatId(line));

        int part1Res = seats.last();
        int part2Res = 0;

        for (int seat = seats.first(); seat < seats.last(); seat++) {
            if (!seats.contains(seat) && seats.contains(seat - 1) && seats.contains(seat + 1)) part2Res = seat;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
