import os
import subprocess


def run_executable():
    build_path = "./build/out"
    if not os.path.exists(build_path):
        raise FileNotFoundError(f"The executable {build_path} does not exist.")

    runs = 250  # Number of times to run the executable
    for i in range(runs):
        print(f"Run {i + 1}/{runs}")
        subprocess.run([build_path], check=True)


if __name__ == "__main__":
    run_executable()
