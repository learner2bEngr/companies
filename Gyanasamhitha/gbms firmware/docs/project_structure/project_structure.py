import os
import argparse

def generate_tree(dir_path, ignored_items, max_depth, current_depth=0, prefix="", verbose=False):
    if current_depth > max_depth:
        return ""
    
    tree_str = ""
    if prefix == "":  # top-level, add root directory
        tree_str = f".\n|___{os.path.basename(dir_path)}\n"
        prefix = "|   "

    try:
        files = sorted(os.listdir(dir_path)) if os.path.isdir(dir_path) else []
    except PermissionError:
        return f"{prefix}[Permission Denied]\n"

    for i, file in enumerate(files):
        if file in ignored_items:
            continue  # Skip ignored items
        path = os.path.join(dir_path, file)
        if os.path.isdir(path):
            new_line = f"{prefix}+---[D] {file}\n"   # [D] for Directory
            tree_str += new_line
            if verbose:
                print(new_line, end='')  # Print only the new line  
            new_prefix = prefix + ("    " if i == len(files) - 1 else "|   ")
            tree_str += generate_tree(path, ignored_items, max_depth, current_depth + 1, new_prefix, verbose)
        elif os.path.islink(path):
            new_line = f"{prefix}|---[L] {file}\n"   # [L] for Symbolic Link
            tree_str += new_line
            if verbose:
                print(new_line, end='')  # Print only the new line  
        else:
            new_line = f"{prefix}|---[F] {file}\n"   # [F] for File
            tree_str += new_line
            if verbose:
                print(new_line, end='')  # Print only the new line  

    return tree_str

def parse_arguments():
    parser = argparse.ArgumentParser(description='Generate a tree structure of a directory.')
    parser.add_argument('dir_path', type=str, help='The directory path for which to generate the tree.')
    parser.add_argument('-o', '--output', default='projectstructure.md', help='Output filename (default: projectstructure.md)')
    parser.add_argument('-d', '--depth', type=int, default=float('inf'), help='Maximum depth for directory traversal (default: no limit)')
    parser.add_argument('-v', '--verbose', action='store_true', help='Enable verbose mode')
    parser.add_argument('-i', '--ignore', nargs='*', default=['.git', 'node_modules','debug'], help='List of directory or file names to ignore (default: .git, node_modules)')
    
    return parser.parse_args()

def main():
    args = parse_arguments()

    # Check if the file is writable
    try:
        with open(args.output, "a"):
            pass
    except IOError as e:
        print(f"Unable to write to the file '{args.output}': {e}")
        sys.exit(1)

    tree = generate_tree(args.dir_path, args.ignore, args.depth, verbose=args.verbose)

    try:
        with open(args.output, "w") as file:
            file.write("```markdown\n")
            file.write(tree)
            file.write("```\n")
        print(f"Project structure written to {args.output}")
    except Exception as e:
        print(f"An unexpected error occurred while writing to the file: {e}")


if __name__ == "__main__":
    main()
