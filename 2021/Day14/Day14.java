import java.util.*;

import java.io.*;

public class Day14 {

    static int findMax(Collection<Integer> list) {
        Iterator<Integer> iterator = list.iterator();
        int max = 0;
        while (iterator.hasNext()) {
            int currentElement = iterator.next();
            if (currentElement > max) {
                max = currentElement;
            }
        }
        return max;
    }

    static int findMin(Collection<Integer> list) {
        Iterator<Integer> iterator = list.iterator();
        int min = iterator.next();
        while (iterator.hasNext()) {
            int currentElement = iterator.next();
            if (currentElement < min) {
                min = currentElement;
            }
        }
        return min;
    }
    
    static int partA(Scanner fileReader) {
        Map<String, String> intersectionRules = new HashMap<String, String>();
        String polymerTemplate = fileReader.nextLine();
        String newPolymer = "";
        fileReader.nextLine();
        while (fileReader.hasNext()) {
            String currentLine = fileReader.nextLine();
            String[] currentRule = currentLine.split(" -> ");
            intersectionRules.put(currentRule[0], currentRule[1]);
        }

        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < polymerTemplate.length() - 1; j++) {
                String currentPair = polymerTemplate.substring(j, j + 2);
                if (intersectionRules.containsKey(currentPair)) {
                    if (j == 0) {
                        newPolymer += currentPair.charAt(0);
                    }
                    newPolymer += intersectionRules.get(currentPair);
                    newPolymer += currentPair.charAt(1);
                } else {
                    newPolymer += currentPair;
                }
            }
            polymerTemplate = newPolymer;
            newPolymer = "";
        }

        // Now we need to count the occurrences of all the letters
        Map<String, Integer> letterOccurrences = new HashMap<String, Integer>();
        Set<String> letters = new HashSet<String>();
        int polymerLength = polymerTemplate.length();
        for (int i = 0; i < polymerLength; i++) {
            String currentLetter = String.valueOf(polymerTemplate.charAt(i));
            if (letters.contains(currentLetter)) {
                letterOccurrences.put(currentLetter, letterOccurrences.get(currentLetter) + 1);
            } else {
                letters.add(currentLetter);
                letterOccurrences.put(currentLetter, 1);
            }
        }

        Collection<Integer> occurrences = letterOccurrences.values();
        int max = findMax(occurrences);
        int min = findMin(occurrences);
        return max - min;
    }

    static long partB(Scanner fileReader) {
        // The polymer doubles each step, so only count how many times each pair appears
        Map<String, String> intersectionRules = new HashMap<String, String>();
        String polymerTemplate = fileReader.nextLine();
        fileReader.nextLine();
        while (fileReader.hasNext()) {
            String[] currentRule = fileReader.nextLine().split(" -> ");
            intersectionRules.put(currentRule[0], currentRule[1]);
        }

        Map<String, Long> pairOccurrences = new HashMap<String, Long>();
        for (int j = 0; j < polymerTemplate.length() - 1; j++) {
            pairOccurrences.merge(polymerTemplate.substring(j, j + 2), 1L, Long::sum);
        }

        for (int i = 0; i < 40; i++) {
            Map<String, Long> newOccurrences = new HashMap<String, Long>();
            for (Map.Entry<String, Long> pair : pairOccurrences.entrySet()) {
                String currentPair = pair.getKey();
                String inserted = intersectionRules.get(currentPair);
                newOccurrences.merge(currentPair.charAt(0) + inserted, pair.getValue(), Long::sum);
                newOccurrences.merge(inserted + currentPair.charAt(1), pair.getValue(), Long::sum);
            }
            pairOccurrences = newOccurrences;
        }

        // Every letter is the first of a pair, except the last letter of the polymer, which never changes
        Map<String, Long> letterOccurrences = new HashMap<String, Long>();
        for (Map.Entry<String, Long> pair : pairOccurrences.entrySet()) {
            letterOccurrences.merge(pair.getKey().substring(0, 1), pair.getValue(), Long::sum);
        }
        letterOccurrences.merge(polymerTemplate.substring(polymerTemplate.length() - 1), 1L, Long::sum);

        return Collections.max(letterOccurrences.values()) - Collections.min(letterOccurrences.values());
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