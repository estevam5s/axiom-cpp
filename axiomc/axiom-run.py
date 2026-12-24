#!/usr/bin/env python3
"""
Axiom++ Runner v1.2.0 - Enhanced Runner
"""

import os
import sys
import subprocess
import argparse

AXIOMC_DIR = os.path.dirname(os.path.abspath(__file__))
AXIOMC_PY = os.path.join(AXIOMC_DIR, "axiomc.py")
EXAMPLES_DIR = os.path.join(AXIOMC_DIR, "..", "examples", "complete")
TMP_DIR = "/tmp"

EXAMPLES = {
    "1": "ex01_hello_world",
    "2": "ex02_variables", 
    "3": "ex03_operators",
    "4": "ex04_control_flow",
    "5": "ex05_loops",
    "6": "ex06_functions",
    "7": "ex07_closures",
    "8": "ex08_classes",
    "9": "ex09_inheritance",
    "10": "ex10_interfaces",
    "11": "ex11_generics",
    "12": "ex12_option_result",
    "13": "ex13_functional",
    "14": "ex14_collections",
    "15": "ex15_contracts",
    "16": "ex16_actor_model",
    "17": "ex17_encapsulation",
    "18": "ex18_enums",
    "19": "ex19_algorithms",
    "20": "ex20_comprehensive",
}

def print_header():
    print("=" * 50)
    print("   Axiom++ Runner v1.2.0")
    print("=" * 50)
    print()

def print_examples():
    print("Available examples:")
    print("-" * 40)
    for num, name in EXAMPLES.items():
        print(f"  {num:>2}. {name}")
    print()

def compile_and_run(example_name):
    axpp_file = os.path.join(EXAMPLES_DIR, f"{example_name}.axpp")
    cpp_file = os.path.join(TMP_DIR, f"{example_name}.cpp")
    binary_file = os.path.join(TMP_DIR, example_name)
    
    if not os.path.exists(axpp_file):
        print(f"Error: File not found: {axpp_file}")
        return False
    
    print(f"Transpiling {example_name}.axpp -> {example_name}.cpp")
    
    result = subprocess.run(
        ["python3", AXIOMC_PY, axpp_file, "-o", cpp_file],
        capture_output=True,
        text=True
    )
    
    if result.returncode != 0:
        print(f"Transpilation error:")
        print(result.stderr)
        return False
    
    print(f"Compiling {example_name}.cpp -> {example_name}")
    
    result = subprocess.run(
        ["clang++", "-std=c++17", "-stdlib=libc++", cpp_file, "-o", binary_file],
        capture_output=True,
        text=True
    )
    
    if result.returncode != 0:
        print(f"Compilation error:")
        print(result.stderr)
        return False
    
    print(f"Running {example_name}")
    print("=" * 50)
    
    result = subprocess.run([binary_file], capture_output=True, text=True)
    print(result.stdout)
    
    if result.stderr:
        print("Errors:", result.stderr)
    
    return True

def main():
    print_header()
    
    parser = argparse.ArgumentParser(description="Axiom++ Runner")
    parser.add_argument("example", nargs="?", help="Example number or name (1-20)")
    parser.add_argument("-l", "--list", action="store_true", help="List available examples")
    
    args = parser.parse_args()
    
    if args.list:
        print_examples()
        return
    
    if not args.example:
        print("Usage: axiom-run <example>")
        print("   or: axiom-run --list")
        print()
        print_examples()
        return
    
    example = args.example
    
    if example.isdigit():
        if example in EXAMPLES:
            example = EXAMPLES[example]
        else:
            print(f"Error: Invalid number. Use 1-20.")
            return
    else:
        if not example.endswith(".axpp"):
            example = example + ".axpp"
    
    example_name = example.replace(".axpp", "")
    compile_and_run(example_name)

if __name__ == "__main__":
    main()
