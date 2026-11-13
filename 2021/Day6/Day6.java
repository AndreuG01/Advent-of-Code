import java.util.*;
import java.io.*;

public class Day6 {
    static ArrayList<Integer> fromStrToInt(String[] strArray) {
        int lengthArray = strArray.length;
        ArrayList<Integer> intArray = new ArrayList<Integer>();

        for (int i = 0; i < lengthArray; i++) {
            intArray.add(Integer.parseInt(strArray[i]));
        }
        return intArray;
    }

    static int partA(Scanner fileReader) {
        String[] strNumbers = fileReader.nextLine().split(",");
        ArrayList<Integer> intNumbers = fromStrToInt(strNumbers);

        for (int i = 0; i < 80; i++) {
            int currentSize = intNumbers.size();
            for (int j = 0; j < currentSize; j++) {
                int currentNumber = intNumbers.get(j);
                if (currentNumber > 0) {
                    intNumbers.set(j, currentNumber - 1);
                } else if (currentNumber == 0) {
                    intNumbers.set(j, 6);
                    intNumbers.add(8);
                }
            }
        }

        return intNumbers.size();
    }

    static long partB(Scanner fileReader) {
        // Non quadratic: fish with the same timer behave the same, so only count how many there are
        ArrayList<Integer> intNumbers = fromStrToInt(fileReader.nextLine().split(","));
        long[] fishPerTimer = new long[9];
        for (int number : intNumbers) {
            fishPerTimer[number] += 1;
        }

        for (int i = 0; i < 256; i++) {
            long newFish = fishPerTimer[0];
            for (int timer = 0; timer < 8; timer++) {
                fishPerTimer[timer] = fishPerTimer[timer + 1];
            }
            fishPerTimer[6] += newFish;
            fishPerTimer[8] = newFish;
        }

        long total = 0;
        for (long fish : fishPerTimer) {
            total += fish;
        }
        return total;
    }

    public static void main(String[] args) {
        try {
            Scanner fileReaderA = new Scanner(new File(args[0]));
            Scanner fileReaderB = new Scanner(new File(args[0]));
            
            
            // Data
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