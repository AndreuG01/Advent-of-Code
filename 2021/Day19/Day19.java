import java.util.*;

import java.io.*;

public class Day19 {

    static List<List<int[]>> readScanners(Scanner fileReader) {
        List<List<int[]>> scanners = new ArrayList<List<int[]>>();
        while (fileReader.hasNext()) {
            String currentLine = fileReader.nextLine();
            if (currentLine.startsWith("---")) {
                scanners.add(new ArrayList<int[]>());
            } else if (!currentLine.equals("")) {
                String[] coordinates = currentLine.split(",");
                scanners.get(scanners.size() - 1).add(new int[] {
                    Integer.parseInt(coordinates[0]), Integer.parseInt(coordinates[1]), Integer.parseInt(coordinates[2])
                });
            }
        }
        return scanners;
    }

    // The 24 rotations: {axis for x, axis for y, axis for z, sign for x, sign for y, sign for z}
    static List<int[]> allRotations() {
        int[][] orders = {{0, 1, 2}, {1, 2, 0}, {2, 0, 1}, {0, 2, 1}, {2, 1, 0}, {1, 0, 2}};
        List<int[]> rotations = new ArrayList<int[]>();
        for (int i = 0; i < orders.length; i++) {
            int orderSign = i < 3 ? 1 : -1;  // the last 3 orders swap two axes, which mirrors the space
            for (int signs = 0; signs < 8; signs++) {
                int signX = (signs & 1) == 0 ? 1 : -1;
                int signY = (signs & 2) == 0 ? 1 : -1;
                int signZ = (signs & 4) == 0 ? 1 : -1;
                if (orderSign * signX * signY * signZ == 1) {  // skip the mirrored ones
                    rotations.add(new int[] {orders[i][0], orders[i][1], orders[i][2], signX, signY, signZ});
                }
            }
        }
        return rotations;
    }

    static List<int[]> rotate(List<int[]> beacons, int[] rotation) {
        List<int[]> rotated = new ArrayList<int[]>();
        for (int[] beacon : beacons) {
            rotated.add(new int[] {
                beacon[rotation[0]] * rotation[3], beacon[rotation[1]] * rotation[4], beacon[rotation[2]] * rotation[5]
            });
        }
        return rotated;
    }

    // If 12 beacons match, returns the position of the second scanner seen from the first one
    static int[] findOffset(List<int[]> known, List<int[]> rotated) {
        Map<String, Integer> offsets = new HashMap<String, Integer>();
        for (int[] first : known) {
            for (int[] second : rotated) {
                int[] offset = {first[0] - second[0], first[1] - second[1], first[2] - second[2]};
                if (offsets.merge(Arrays.toString(offset), 1, Integer::sum) >= 12) {
                    return offset;
                }
            }
        }
        return null;
    }

    // Puts every scanner in the coordinates of scanner 0. Returns the scanner positions and fills allBeacons.
    static List<int[]> alignScanners(List<List<int[]>> scanners, Set<String> allBeacons) {
        List<int[]> rotations = allRotations();
        List<int[]> positions = new ArrayList<int[]>();
        positions.add(new int[] {0, 0, 0});

        List<List<int[]>> aligned = new ArrayList<List<int[]>>();
        aligned.add(scanners.get(0));
        List<List<int[]>> pending = new ArrayList<List<int[]>>(scanners.subList(1, scanners.size()));

        for (int current = 0; current < aligned.size(); current++) {
            Iterator<List<int[]>> iterator = pending.iterator();
            while (iterator.hasNext()) {
                List<int[]> scanner = iterator.next();
                for (int[] rotation : rotations) {
                    List<int[]> rotated = rotate(scanner, rotation);
                    int[] offset = findOffset(aligned.get(current), rotated);
                    if (offset != null) {
                        for (int[] beacon : rotated) {
                            beacon[0] += offset[0];
                            beacon[1] += offset[1];
                            beacon[2] += offset[2];
                        }
                        aligned.add(rotated);
                        positions.add(offset);
                        iterator.remove();
                        break;
                    }
                }
            }
        }

        for (List<int[]> beacons : aligned) {
            for (int[] beacon : beacons) {
                allBeacons.add(Arrays.toString(beacon));
            }
        }
        return positions;
    }

    static int partA(Scanner fileReader) {
        Set<String> allBeacons = new HashSet<String>();
        alignScanners(readScanners(fileReader), allBeacons);
        return allBeacons.size();
    }

    static int partB(Scanner fileReader) {
        List<int[]> positions = alignScanners(readScanners(fileReader), new HashSet<String>());
        int best = 0;
        for (int[] first : positions) {
            for (int[] second : positions) {
                best = Math.max(best, Math.abs(first[0] - second[0]) + Math.abs(first[1] - second[1]) + Math.abs(first[2] - second[2]));
            }
        }
        return best;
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
