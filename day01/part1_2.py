from collections import Counter
from functools import reduce

def main():
  with open("./inputs/input.txt") as fp:
    counter = Counter( [ int(line.strip()) for line in fp.readlines() ] )
    sorted_ids = counter.most_common()
    
    top_three_ids = [ v[0] for v in sorted_ids[:3] ]
    top_three_multiplied = reduce(lambda i1, i2: i1 * i2, top_three_ids, 1)
    print("Part 1: ", top_three_multiplied)

    bottom_three_ids = [ v[0] for v in sorted_ids[-3:] ]
    bottom_three_multiplied = reduce(lambda i1, i2: i1 * i2, bottom_three_ids, 1)
    print("Part 2: ", bottom_three_multiplied)
    
if __name__ == "__main__":
  main()