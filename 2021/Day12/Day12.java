import java.util.*;

import java.io.*;


class Node {
    private String content;
    private List<Node> next;

    public Node(String content) {
        this.content = content;
        next = new ArrayList<Node>();
    }
    public String getContent() { return content; }
    public List<Node> getNext() { return next; }

    public void appendChild(Node childNode) {
        next.add(childNode);
    }
    public boolean isBig() {
        return content.toUpperCase().compareTo(content) == 0;
    }
    public boolean isStart() {
        return content.compareTo("start") == 0;
    }
    public boolean isEnd() {
        return content.compareTo("end") == 0;
    }
}

public class Day12 {

    static Node buildGraph(Scanner fileReader) {
        Map<String, Node> allNodes = new HashMap<String, Node>();
        while (fileReader.hasNext()) {
            String[] content = fileReader.nextLine().split("-");
            Node node1 = allNodes.computeIfAbsent(content[0], Node::new);
            Node node2 = allNodes.computeIfAbsent(content[1], Node::new);
            node1.appendChild(node2);
            node2.appendChild(node1);
        }
        return allNodes.get("start");
    }

    // Depth first search. visitedSmall has the small caves of the current path.
    static int countPaths(Node node, Set<String> visitedSmall, boolean canRepeat) {
        if (node.isEnd()) {
            return 1;
        }
        int paths = 0;
        for (Node child : node.getNext()) {
            if (child.isStart()) {
                continue;
            }
            if (child.isBig()) {
                paths += countPaths(child, visitedSmall, canRepeat);
            } else if (!visitedSmall.contains(child.getContent())) {
                visitedSmall.add(child.getContent());
                paths += countPaths(child, visitedSmall, canRepeat);
                visitedSmall.remove(child.getContent());
            } else if (canRepeat) {
                // Second visit to this small cave: it stays in visitedSmall and no more repeats are allowed
                paths += countPaths(child, visitedSmall, false);
            }
        }
        return paths;
    }

    static int partA(Scanner fileReader) {
        return countPaths(buildGraph(fileReader), new HashSet<String>(), false);
    }

    static int partB(Scanner fileReader) {
        return countPaths(buildGraph(fileReader), new HashSet<String>(), true);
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