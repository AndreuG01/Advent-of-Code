import java.util.*;

import java.io.*;

class Cuboid {
    public int x1, x2, y1, y2, z1, z2;
    public int sign;

    public Cuboid(int x1, int x2, int y1, int y2, int z1, int z2, int sign) {
        this.x1 = x1;
        this.x2 = x2;
        this.y1 = y1;
        this.y2 = y2;
        this.z1 = z1;
        this.z2 = z2;
        this.sign = sign;
    }

    public long volume() {
        return sign * (long) (x2 - x1 + 1) * (y2 - y1 + 1) * (z2 - z1 + 1);
    }

    public boolean isSmall() {
        return x1 >= -50 && x2 <= 50 && y1 >= -50 && y2 <= 50 && z1 >= -50 && z2 <= 50;
    }

    // The overlap with other, with the opposite sign of this one, or null if they don't touch
    public Cuboid overlap(Cuboid other) {
        int newX1 = Math.max(x1, other.x1), newX2 = Math.min(x2, other.x2);
        int newY1 = Math.max(y1, other.y1), newY2 = Math.min(y2, other.y2);
        int newZ1 = Math.max(z1, other.z1), newZ2 = Math.min(z2, other.z2);
        if (newX1 > newX2 || newY1 > newY2 || newZ1 > newZ2) {
            return null;
        }
        return new Cuboid(newX1, newX2, newY1, newY2, newZ1, newZ2, -sign);
    }
}

public class Day22 {

    static long reboot(Scanner fileReader, boolean onlySmall) {
        // Every step cancels what it overlaps by adding the overlap with the opposite sign.
        // The cubes that are on is then the sum of all the signed volumes.
        List<Cuboid> cuboids = new ArrayList<Cuboid>();
        while (fileReader.hasNext()) {
            String currentLine = fileReader.nextLine();
            boolean on = currentLine.startsWith("on");
            String[] numbers = currentLine.replaceAll("[^0-9-]+", " ").trim().split(" ");
            Cuboid step = new Cuboid(
                Integer.parseInt(numbers[0]), Integer.parseInt(numbers[1]),
                Integer.parseInt(numbers[2]), Integer.parseInt(numbers[3]),
                Integer.parseInt(numbers[4]), Integer.parseInt(numbers[5]), 1
            );
            if (onlySmall && !step.isSmall()) {
                continue;
            }

            List<Cuboid> added = new ArrayList<Cuboid>();
            for (Cuboid cuboid : cuboids) {
                Cuboid overlap = cuboid.overlap(step);
                if (overlap != null) {
                    added.add(overlap);
                }
            }
            if (on) {
                added.add(step);
            }
            cuboids.addAll(added);
        }

        long total = 0;
        for (Cuboid cuboid : cuboids) {
            total += cuboid.volume();
        }
        return total;
    }

    static long partA(Scanner fileReader) {
        return reboot(fileReader, true);
    }

    static long partB(Scanner fileReader) {
        return reboot(fileReader, false);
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
