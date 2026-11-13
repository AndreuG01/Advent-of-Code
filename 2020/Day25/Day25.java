import java.nio.file.*;

public class Day25 {
    static final long MODULUS = 20201227;

    public static void main(String[] args) throws Exception {
        String[] lines = Files.readString(Path.of(args[0])).strip().split("\n");
        long cardKey = Long.parseLong(lines[0]);
        long doorKey = Long.parseLong(lines[1]);

        // The card's loop size is how many times 7 has to be transformed to get its key.
        // The door's key is transformed at the same time, so it ends as the encryption key
        long value = 1;
        long part1Res = 1;
        while (value != cardKey) {
            value = value * 7 % MODULUS;
            part1Res = part1Res * doorKey % MODULUS;
        }
        int part2Res = 0;

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
