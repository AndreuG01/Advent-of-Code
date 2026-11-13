import java.util.*;

import java.io.*;


public class Day16 {
    private static HashMap<String, String> hexDecimalMap;
    public static final int GROUP_LENGTH = 5;
    private static String bits;
    private static int position;
    private static long versionSum;

    static void initHashMap() {
        hexDecimalMap = new HashMap<String, String>();
        hexDecimalMap.put("0", "0000");
        hexDecimalMap.put("1", "0001");
        hexDecimalMap.put("2", "0010");
        hexDecimalMap.put("3", "0011");
        hexDecimalMap.put("4", "0100");
        hexDecimalMap.put("5", "0101");
        hexDecimalMap.put("6", "0110");
        hexDecimalMap.put("7", "0111");
        hexDecimalMap.put("8", "1000");
        hexDecimalMap.put("9", "1001");
        hexDecimalMap.put("A", "1010");
        hexDecimalMap.put("B", "1011");
        hexDecimalMap.put("C", "1100");
        hexDecimalMap.put("D", "1101");
        hexDecimalMap.put("E", "1110");
        hexDecimalMap.put("F", "1111");
    }

    static long binaryToDecimal(String binaryNumber) {
        long binary = 0;
        for (int i = 0; i < binaryNumber.length(); i++) {
            binary = binary * 2 + (binaryNumber.charAt(i) - '0');
        }
        return binary;
    }

    static String hexToBinary(String inputLine) {
        StringBuilder binaryRepresentation = new StringBuilder();
        for (int i = 0; i < inputLine.length(); i++) {
            binaryRepresentation.append(hexDecimalMap.get(String.valueOf(inputLine.charAt(i))));
        }
        return binaryRepresentation.toString();
    }

    static long readBits(int amount) {
        long value = binaryToDecimal(bits.substring(position, position + amount));
        position += amount;
        return value;
    }

    static long readLiteral() {
        long value = 0;
        boolean lastGroup = false;
        while (!lastGroup) {
            lastGroup = readBits(1) == 0;
            value = value * 16 + readBits(GROUP_LENGTH - 1);
        }
        return value;
    }

    static long applyOperation(int id, List<Long> values) {
        switch (id) {
            case 0: return values.stream().mapToLong(Long::longValue).sum();
            case 1: return values.stream().reduce(1L, (a, b) -> a * b);
            case 2: return Collections.min(values);
            case 3: return Collections.max(values);
            case 5: return values.get(0) > values.get(1) ? 1 : 0;
            case 6: return values.get(0) < values.get(1) ? 1 : 0;
            default: return values.get(0).equals(values.get(1)) ? 1 : 0;
        }
    }

    // Reads the packet at position, adding its version to versionSum, and returns its value
    static long readPacket() {
        versionSum += readBits(3);
        int id = (int) readBits(3);
        if (id == 4) {
            return readLiteral();
        }

        List<Long> values = new ArrayList<Long>();
        if (readBits(1) == 0) {
            long lengthSubpackets = readBits(15);
            long end = position + lengthSubpackets;
            while (position < end) {
                values.add(readPacket());
            }
        } else {
            long numberSubpackets = readBits(11);
            for (int i = 0; i < numberSubpackets; i++) {
                values.add(readPacket());
            }
        }
        return applyOperation(id, values);
    }

    static long parseTransmission(Scanner fileReader) {
        bits = hexToBinary(fileReader.nextLine());
        position = 0;
        versionSum = 0;
        return readPacket();
    }

    static long partA(Scanner fileReader) {
        parseTransmission(fileReader);
        return versionSum;
    }

    static long partB(Scanner fileReader) {
        return parseTransmission(fileReader);
    }

    public static void main(String[] args) {
        try {
            Scanner fileReaderA = new Scanner(new File(args[0]));
            Scanner fileReaderB = new Scanner(new File(args[0]));
            
            initHashMap();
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