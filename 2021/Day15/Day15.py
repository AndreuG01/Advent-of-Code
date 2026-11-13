import sys
import heapq

file_content = open(sys.argv[1]).read().splitlines()

risk_matrix = [[int(char) for char in line] for line in file_content]


def lowest_risk(risk_matrix: list) -> int:
    # Dijkstra: always continue from the cheapest point reached so far
    num_rows = len(risk_matrix)
    num_columns = len(risk_matrix[0])
    best_risk = {(0, 0): 0}
    queue = [(0, 0, 0)]
    while queue:
        risk, row, column = heapq.heappop(queue)
        if row == num_rows - 1 and column == num_columns - 1: return risk
        if risk > best_risk[(row, column)]: continue
        for i, j in [(row + 1, column), (row - 1, column), (row, column + 1), (row, column - 1)]:
            if 0 <= i < num_rows and 0 <= j < num_columns:
                new_risk = risk + risk_matrix[i][j]
                if new_risk < best_risk.get((i, j), float("inf")):
                    best_risk[(i, j)] = new_risk
                    heapq.heappush(queue, (new_risk, i, j))


num_rows = len(risk_matrix)
num_columns = len(risk_matrix[0])

# The real cave is the map repeated 5 times in each direction, with risks going up by one each time
full_matrix = [
    [(risk_matrix[i % num_rows][j % num_columns] + i // num_rows + j // num_columns - 1) % 9 + 1 for j in range(num_columns * 5)]
    for i in range(num_rows * 5)
]

part_1_res = lowest_risk(risk_matrix)
part_2_res = lowest_risk(full_matrix)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
