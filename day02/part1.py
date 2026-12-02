from functools import cache

@cache
def distance(source:str, dest:str) -> int:
  paths = "roygbv"
  
  if source == dest:
    return len(paths)

  source_ix = paths.find(source)

  i = (source_ix + 1) % len(paths)
  total_moves = 1
  while paths[i] != dest:
    i += 1
    i = i % len(paths)
    total_moves += 1

  return total_moves

def main():
  with open("./inputs/input.txt") as fp:
    command = fp.read().strip()
    current_path = "r"
    total = 0
    for target_path in command:
      total += distance(current_path, target_path)
      current_path = target_path

  print("total: ", total)

if __name__ == "__main__":
  main()