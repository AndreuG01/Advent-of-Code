import java.io.File;
import java.io.FileNotFoundException;
import java.util.ArrayList;
import java.util.Scanner;

public class Day1 {
    static int partA(Scanner fileReader) {
        int numIncreases = 0;
        int previousNumber = fileReader.nextInt();
        while (fileReader.hasNext()) {
            int currentNumber = fileReader.nextInt();
            if (currentNumber > previousNumber) {
                numIncreases += 1;
            }
            previousNumber = currentNumber;
        }
        return numIncreases;
    }

    static int partB(Scanner fileReader) {
        ArrayList<Integer> storedData = new ArrayList<Integer>();
        int idx = 0;
        int numIncreases = 0;
        while (fileReader.hasNext()) {
            storedData.add(fileReader.nextInt());
            if (idx >= 3) {
                int currentSum = storedData.get(idx) + storedData.get(idx - 1) + storedData.get(idx - 2);
                int previousSum = storedData.get(idx - 1) + storedData.get(idx - 2) + storedData.get(idx - 3);
                if (currentSum > previousSum) {
                    numIncreases += 1;
                }
            }
            idx += 1;
        }

        return numIncreases;
    }
    public static void main(String[] args) {
        try {
            File inputData = new File(args[0]);
            Scanner fileReaderA = new Scanner(inputData);
            Scanner fileReaderB = new Scanner(inputData);
            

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