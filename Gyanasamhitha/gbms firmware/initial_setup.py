import os
import subprocess
import sys

# ANSI color codes
RED = "\033[91m"
GREEN = "\033[92m"
RESET = "\033[0m"

def run_command(command):
    try:
        subprocess.check_call(command, stderr=subprocess.STDOUT)
    except subprocess.CalledProcessError as e:
        command_str = ' '.join(command) if isinstance(command, list) else command
        error_message = e.output.decode() if e.output else "Unknown error"
        print(f"{RED}Failed to execute: {command_str}{RESET}")
        print(f"{RED}Error: {error_message}{RESET}")
        sys.exit(1)

def setup_virtual_environment():
    script_dir = os.path.dirname(os.path.realpath(__file__))
    venv_path = os.path.join(script_dir, '..', '.venv')
    if not os.path.exists(venv_path):
        print(f"{GREEN}Setting up virtual environment...{RESET}")
        run_command([sys.executable, '-m', 'venv', venv_path])
    return script_dir

def activate_virtual_environment_and_install(script_dir):
    print(f"{GREEN}Activating virtual environment and installing packages...{RESET}")

    if os.name == 'nt':  # Windows
        script_path = os.path.join(script_dir, '..', '.venv', 'Scripts')
        python_executable = os.path.join(script_path, 'python.exe')
    else:  # Unix/Linux
        script_path = os.path.join(script_dir, '..', '.venv', 'bin')
        python_executable = os.path.join(script_path, 'python')

    commands = [
        [python_executable, '-m', 'pip', 'install', 'west'],
        [python_executable, '-m', 'west', 'init', '-l', '.'],
        [python_executable, '-m', 'west', 'update'],
        [python_executable, '-m', 'pip', 'install', '-r', os.path.join(script_dir, '..', 'zephyr', 'scripts', 'requirements.txt')]
    ]

    for cmd in commands:
        run_command(cmd)

def main():
    script_dir = setup_virtual_environment()
    activate_virtual_environment_and_install(script_dir)
    print(f"{GREEN}Environment setup completed successfully.{RESET}")
    
    print(f" \n\n----------------- {RED} Please Modify the \"C_Cpp.default.compilerPath\" path in \"zephyr.code-workspace\" file .{RESET}  ----------------- \n\n")

if __name__ == "__main__":
    main()
