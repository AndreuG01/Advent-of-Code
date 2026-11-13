import java.nio.file.*;

public class Day6 {
    public static void main(String[] args) throws Exception {
        int part1Res = 0;
        int part2Res = 0;

        for (String group : Files.readString(Path.of(args[0])).strip().split("\n\n")) {
            // One bit per question: union for anyone, intersection for everyone
            int anyone = 0;
            int everyone = -1;
            for (String person : group.split("\n")) {
                int bits = 0;
                for (char c : person.toCharArray()) bits |= 1 << (c - 'a');
                anyone |= bits;
                everyone &= bits;
            }
            part1Res += Integer.bitCount(anyone);
            part2Res += Integer.bitCount(everyone);
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
