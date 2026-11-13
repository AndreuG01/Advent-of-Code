import java.util.*;

import java.io.*;

public class Day17 {

    static int[] readTarget(Scanner fileReader) {
        // "target area: x=20..30, y=-10..-5"
        String[] numbers = fileReader.nextLine().replaceAll("[^0-9-]+", " ").trim().split(" ");
        int[] target = new int[4];
        for (int i = 0; i < 4; i++) {
            target[i] = Integer.parseInt(numbers[i]);
        }
        return target;
    }

    // Returns the highest y reached, or -1 if the probe never stops inside the target
    static int launch(int velocityX, int velocityY, int[] target) {
        int x = 0, y = 0, highest = 0;
        while (x <= target[1] && y >= target[2]) {
            x += velocityX;
            y += velocityY;
            highest = Math.max(highest, y);
            if (x >= target[0] && x <= target[1] && y >= target[2] && y <= target[3]) {
                return highest;
            }
            velocityX = Math.max(velocityX - 1, 0);
            velocityY -= 1;
        }
        return -1;
    }

    static int partA(Scanner fileReader) {
        int[] target = readTarget(fileReader);
        int best = 0;
        for (int velocityX = 1; velocityX <= target[1]; velocityX++) {
            // Going up, the probe comes back to y = 0 with the same speed, so a bigger velocityY overshoots
            for (int velocityY = target[2]; velocityY <= -target[2]; velocityY++) {
                best = Math.max(best, launch(velocityX, velocityY, target));
            }
        }
        return best;
    }

    static int partB(Scanner fileReader) {
        int[] target = readTarget(fileReader);
        int hits = 0;
        for (int velocityX = 1; velocityX <= target[1]; velocityX++) {
            for (int velocityY = target[2]; velocityY <= -target[2]; velocityY++) {
                if (launch(velocityX, velocityY, target) != -1) {
                    hits += 1;
                }
            }
        }
        return hits;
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
