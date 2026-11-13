import java.nio.file.*;
import java.util.*;

public class Day23 {
    static int[] play(int[] cups, int moves) {
        // nextCup[c] = the cup clockwise of c, so moving cups is only changing three links
        int total = cups.length;
        int[] nextCup = new int[total + 1];
        for (int i = 0; i < total; i++) nextCup[cups[i]] = cups[(i + 1) % total];

        int current = cups[0];
        for (int move = 0; move < moves; move++) {
            int first = nextCup[current];
            int second = nextCup[first];
            int third = nextCup[second];

            int destination = current > 1 ? current - 1 : total;
            while (destination == first || destination == second || destination == third) {
                destination = destination > 1 ? destination - 1 : total;
            }

            nextCup[current] = nextCup[third];
            nextCup[third] = nextCup[destination];
            nextCup[destination] = first;
            current = nextCup[current];
        }
        return nextCup;
    }

    public static void main(String[] args) throws Exception {
        int[] labels = Files.readString(Path.of(args[0])).strip().chars().map(c -> c - '0').toArray();

        int[] nextCup = play(labels, 100);
        StringBuilder part1Res = new StringBuilder();
        for (int cup = nextCup[1]; cup != 1; cup = nextCup[cup]) part1Res.append(cup);

        // Part 2: the same game with many more cups
        int[] cups = new int[1000000];
        System.arraycopy(labels, 0, cups, 0, labels.length);
        int cup = Arrays.stream(labels).max().getAsInt() + 1;
        for (int i = labels.length; i < cups.length; i++) cups[i] = cup++;
        nextCup = play(cups, 10000000);
        long part2Res = (long) nextCup[1] * nextCup[nextCup[1]];

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
