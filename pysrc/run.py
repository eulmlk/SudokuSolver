from os import system


def check():
    with open("out.txt", "r") as file:
        for line in file:
            if line == "Simple Coloring\n":
                return True

    return False


system("touch out.txt")
system("rm out.txt")
system("touch out.txt")
count = 0

while not check():
    count += 1
    print(f"Attempt {count}")

    system("./build/out > out.txt")
