import java.nio.file.*;

public class Day2 {
    public static void main(String[] args) throws Exception {
        int part1Res = 0;
        int part2Res = 0;

        for (String line : Files.readString(Path.of(args[0])).strip().split("\n")) {
            // e.g. "1-3 a: abcde"
            String[] words = line.split(" ");
            String[] limits = words[0].split("-");
            int low = Integer.parseInt(limits[0]);
            int high = Integer.parseInt(limits[1]);
            char letter = words[1].charAt(0);
            String password = words[2];

            long count = password.chars().filter(c -> c == letter).count();
            if (low <= count && count <= high) part1Res++;
            // The positions start at 1, and exactly one of them can have the letter
            if ((password.charAt(low - 1) == letter) != (password.charAt(high - 1) == letter)) part2Res++;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
