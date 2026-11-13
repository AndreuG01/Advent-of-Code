import sys

file_content = open(sys.argv[1]).read().splitlines()


class Directory:
    def __init__(self, parent):
        self.parent = parent
        self.dirs = {}  # Names repeat in different places of the tree, so only look among the children
        self.files = []

    def size_files_dir(self, all_sizes) -> int:
        res = sum(self.files) + sum([child.size_files_dir(all_sizes) for child in self.dirs.values()])
        all_sizes.append(res)
        return res


root = Directory(None)
curr_dir = root

for line in file_content:
    parts = line.split(" ")
    if parts[0] == "$":
        if parts[1] == "cd":
            if parts[2] == "/": curr_dir = root
            elif parts[2] == "..": curr_dir = curr_dir.parent
            else: curr_dir = curr_dir.dirs[parts[2]]
    elif parts[0] == "dir":
        curr_dir.dirs[parts[1]] = Directory(curr_dir)
    else:
        curr_dir.files.append(int(parts[0]))

all_sizes = []
used = root.size_files_dir(all_sizes)

part_1_res = sum([size for size in all_sizes if size <= 100000])

# The disk has 70000000, and the update needs 30000000 free
to_free = 30000000 - (70000000 - used)
part_2_res = min([size for size in all_sizes if size >= to_free])


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")
