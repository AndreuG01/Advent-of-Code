import java.util.*;

import java.io.*;

public class Day21 {

    // How many of the 27 ways of rolling three times give each total, starting at total 3
    private static final int[] ROLL_WAYS = {1, 3, 6, 7, 6, 3, 1};
    private static Map<String, long[]> cache = new HashMap<String, long[]>();

    static int[] readPositions(Scanner fileReader) {
        int[] positions = new int[2];
        for (int i = 0; i < 2; i++) {
            String[] parts = fileReader.nextLine().split(": ");
            positions[i] = Integer.parseInt(parts[1]) - 1;  // from 0 to 9, so it can wrap with %
        }
        return positions;
    }

    static int partA(Scanner fileReader) {
        int[] positions = readPositions(fileReader);
        int[] scores = new int[2];
        int rolls = 0;
        int player = 0;
        while (true) {
            int total = 0;
            for (int i = 0; i < 3; i++) {
                total += rolls % 100 + 1;
                rolls += 1;
            }
            positions[player] = (positions[player] + total) % 10;
            scores[player] += positions[player] + 1;
            if (scores[player] >= 1000) {
                return scores[1 - player] * rolls;
            }
            player = 1 - player;
        }
    }

    // Returns the universes won by {the player about to move, the other player}
    static long[] countWins(int position, int score, int otherPosition, int otherScore) {
        String key = position + "," + score + "," + otherPosition + "," + otherScore;
        if (cache.containsKey(key)) {
            return cache.get(key);
        }
        long[] wins = new long[2];
        for (int i = 0; i < ROLL_WAYS.length; i++) {
            int newPosition = (position + i + 3) % 10;
            int newScore = score + newPosition + 1;
            if (newScore >= 21) {
                wins[0] += ROLL_WAYS[i];
            } else {
                long[] next = countWins(otherPosition, otherScore, newPosition, newScore);
                wins[0] += ROLL_WAYS[i] * next[1];
                wins[1] += ROLL_WAYS[i] * next[0];
            }
        }
        cache.put(key, wins);
        return wins;
    }

    static long partB(Scanner fileReader) {
        int[] positions = readPositions(fileReader);
        long[] wins = countWins(positions[0], 0, positions[1], 0);
        return Math.max(wins[0], wins[1]);
    }

    public static void main(String[] args) {
        try {
            Scanner fileReaderA = new Scanner(new File(args[0]));
            Scanner fileReaderB = new Scanner(new File(args[0]));

            System.out.println("Part 1 res: " + partA(fileReaderA));
            fileReaderA.close();
            System.out.println("Part 2 res: " + partB(fileReaderB));
            fileReaderB.close();

        } catch (FileNotFoundException e) {
            System.out.println("The file could not be found");
            e.printStackTrace();
        }
    }
}
