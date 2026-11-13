import java.nio.file.*;
import java.util.*;

public class Day7 {
    static final String STRENGTH_PART1 = "23456789TJQKA";
    static final String STRENGTH_PART2 = "J23456789TQKA";

    record Hand(String cards, int score) {}

    // Every element is {letter, amount}
    static List<int[]> occurencesHand(String handStr) {
        List<int[]> handMap = new ArrayList<>();
        for (char letter : handStr.toCharArray()) {
            boolean found = false;
            for (int[] elem : handMap) {
                if (elem[0] == letter) {
                    elem[1]++;
                    found = true;
                }
            }
            if (!found) handMap.add(new int[]{letter, 1});
        }

        // Sort letters based on their occurrences
        handMap.sort((a, b) -> b[1] - a[1]);
        return handMap;
    }

    static List<int[]> assignJ(List<int[]> handMap) {
        int numJ = 0;
        for (int[] elem : handMap) {
            if (elem[0] == 'J') {
                numJ = elem[1];
                elem[1] -= numJ;
            }
        }

        if (handMap.get(0)[0] == 'J' && handMap.size() > 1) handMap.get(1)[1] += numJ;
        else handMap.get(0)[1] += numJ;
        return handMap;
    }

    static int countWith(List<int[]> handMap, int amount) {
        int res = 0;
        for (int[] elem : handMap) {
            if (elem[1] == amount) res++;
        }
        return res;
    }

    static int assignScore(List<int[]> handMap) {
        if (countWith(handMap, 5) > 0) return 6;  // Five of a kind
        if (countWith(handMap, 4) > 0) return 5;  // Four of a kind
        if (countWith(handMap, 3) > 0 && countWith(handMap, 2) > 0) return 4;  // Full house
        if (countWith(handMap, 3) > 0) return 3;  // Three of a kind
        if (countWith(handMap, 2) == 2) return 2;  // Two pair
        if (countWith(handMap, 2) > 0) return 1;  // One pair
        return 0;  // High card
    }

    // The strongest hand goes first
    static int compareHands(Hand hand1, Hand hand2, String strength) {
        if (hand1.score != hand2.score) return hand2.score - hand1.score;
        for (int i = 0; i < hand1.cards.length(); i++) {
            char a = hand1.cards.charAt(i);
            char b = hand2.cards.charAt(i);
            if (a != b) return strength.indexOf(b) - strength.indexOf(a);
        }
        return 0;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = Files.readString(Path.of(args[0])).strip().lines().toList();

        List<Hand> handScoresPart1 = new ArrayList<>();
        List<Hand> handScoresPart2 = new ArrayList<>();
        Map<String, Long> bids = new HashMap<>();

        for (String line : fileContent) {
            String hand = line.split(" ")[0];
            bids.put(hand, Long.parseLong(line.split(" ")[1]));
            handScoresPart1.add(new Hand(hand, assignScore(occurencesHand(hand))));
            handScoresPart2.add(new Hand(hand, assignScore(assignJ(occurencesHand(hand)))));
        }

        handScoresPart1.sort((a, b) -> compareHands(a, b, STRENGTH_PART1));
        handScoresPart2.sort((a, b) -> compareHands(a, b, STRENGTH_PART2));

        int totalCards = handScoresPart1.size();
        long part1Res = 0;
        long part2Res = 0;
        for (int i = 0; i < totalCards; i++) {
            part1Res += bids.get(handScoresPart1.get(i).cards) * (totalCards - i);
            part2Res += bids.get(handScoresPart2.get(i).cards) * (totalCards - i);
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}
