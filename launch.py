import subprocess
import sys
import os


def main():
    if len(sys.argv) != 2:
        print("Usage: python launch.py <setpoint_value>")
        sys.exit(1)

    setpoint = sys.argv[1]

    # Path to the executable (assuming CMake builds into the 'build' dir)
    if os.name == 'nt':
        exe_path = os.path.join(".", "build", "can_sim_app.exe")
    else:
        exe_path = os.path.join(".", "build", "can_sim_app")

    if not os.path.exists(exe_path):
        print(f"Error: Executable not found at {exe_path}. Did you build it?")
        sys.exit(1)

    print(f"--- Launching C++ App with Setpoint: {setpoint} ---")

    try:
        # Launch the C++ binary and pass the CLI arguments
        result = subprocess.run([exe_path, setpoint], check=True, text=True)
        print("--- C++ App Exited Successfully ---")
    except subprocess.CalledProcessError as e:
        print(f"--- C++ App Crashed or Returned Error Code {e.returncode} ---")


if __name__ == "__main__":
    main()