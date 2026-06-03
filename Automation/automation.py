import argparse
import os
import shutil
import subprocess
from enum import Enum


class Configuration(Enum):
    Debug = "Debug"
    Release = "Release"


class Action(Enum):
    CLEAN = "clean"
    GENERATE = "generate"
    BUILD = "build"
    CLANG_FORMAT = "clang_format"
    TEST = "test"
    RUN = "run"


##################### manual configuration ####################

class Config:
    BUILD_FOLDER = "build"
    CMAKE_GENERATOR = "Ninja Multi-Config"
    CXX_COMPILER = "clang++"
    FRESH = True
    CLEAN = True
    VERBOSE = False
    FORMAT_DIRS = ["include", "examples"]
    FORMAT_EXTRA = ["main.cpp"]
    FORMAT_EXTENSIONS = [".cpp", ".h", ".hpp"]

###############################################################


def find_ninja():
    found = shutil.which("ninja")
    if found:
        return found
    roots = [os.environ.get("ProgramFiles", ""), os.environ.get("ProgramFiles(x86)", "")]
    tail = r"Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja\ninja.exe"
    for root in roots:
        if not root:
            continue
        for version in ("2022", "2019"):
            for edition in ("Community", "Professional", "Enterprise", "BuildTools"):
                candidate = os.path.join(root, "Microsoft Visual Studio", version, edition, tail)
                if os.path.exists(candidate):
                    return candidate
    return None


def run_command(command):
    if isinstance(command, list):
        result = subprocess.run(command)
    else:
        result = subprocess.run(command, shell=True)
    return result.returncode == 0


def get_generate_command():
    ninja = find_ninja()
    if ninja is None:
        print("Ninja not found. Install Ninja or Visual Studio with the CMake component.")
        return None
    fresh = "--fresh" if Config.FRESH else ""
    return (
        f'cmake .. -G "{Config.CMAKE_GENERATOR}" '
        f'-DCMAKE_MAKE_PROGRAM="{ninja}" '
        f'-DCMAKE_CXX_COMPILER={Config.CXX_COMPILER} {fresh}'
    )


def get_build_command(configuration: Configuration):
    clean_first = "--clean-first" if Config.CLEAN else ""
    verbose = "--verbose" if Config.VERBOSE else ""
    return f"cmake --build . {clean_first} {verbose} --config {configuration.value}"


def remove_build_folder():
    if os.path.exists(Config.BUILD_FOLDER):
        shutil.rmtree(Config.BUILD_FOLDER)
        print(f"Removed {Config.BUILD_FOLDER} folder.")
    else:
        print(f"{Config.BUILD_FOLDER} folder does not exist.")


def generate_project_files():
    if not os.path.exists(Config.BUILD_FOLDER):
        os.makedirs(Config.BUILD_FOLDER)
        print(f"Created {Config.BUILD_FOLDER} folder.")

    command = get_generate_command()
    if command is None:
        return

    os.chdir(Config.BUILD_FOLDER)
    print(f"Generating project files: {command}")
    if run_command(command):
        print("Project files generated successfully.")
    else:
        print("Failed to generate project files.")
    os.chdir("..")


def build_project(configuration: Configuration):
    if not os.path.exists(Config.BUILD_FOLDER):
        print(f"{Config.BUILD_FOLDER} folder does not exist. Run generate first.")
        return

    os.chdir(Config.BUILD_FOLDER)
    command = get_build_command(configuration)
    if run_command(command):
        print(f"Project built successfully in {configuration.value} mode.")
    else:
        print(f"Failed to build project in {configuration.value} mode.")
    os.chdir("..")


def run_tests(configuration: Configuration):
    command = (
        f"ctest --test-dir {Config.BUILD_FOLDER} "
        f"-C {configuration.value} --output-on-failure"
    )
    if not run_command(command):
        print("Some tests failed.")


def run_benchmarks(configuration: Configuration):
    bin_dir = os.path.join(Config.BUILD_FOLDER, "bin", configuration.value)
    if not os.path.isdir(bin_dir):
        print(f"{bin_dir} not found. Build in {configuration.value} mode first.")
        return

    executables = []
    for name in sorted(os.listdir(bin_dir)):
        stem = os.path.splitext(name)[0]
        if stem[:1].isdigit():
            executables.append(os.path.join(bin_dir, name))

    if not executables:
        print(f"No benchmark executables found in {bin_dir}.")
        return

    for exe in executables:
        run_command([exe])


def get_source_files(source_dir):
    source_files = []
    for root, _, files in os.walk(source_dir):
        for file in files:
            if any(file.endswith(ext) for ext in Config.FORMAT_EXTENSIONS):
                source_files.append(os.path.join(root, file))
    return source_files


def run_clang_format():
    format_sources = []
    for directory in Config.FORMAT_DIRS:
        format_sources += get_source_files(directory)
    for extra in Config.FORMAT_EXTRA:
        if os.path.exists(extra):
            format_sources.append(extra)

    if not format_sources:
        print("No source files found to format.")
        return

    command = ["clang-format", "-i"] + format_sources
    if run_command(command):
        print("Clang-format successfully applied.")
    else:
        print("Error running clang-format.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="CMake Automation Script")
    parser.add_argument("action", type=Action, choices=list(Action), help="Action to perform")
    parser.add_argument(
        "--configuration", type=Configuration, choices=list(Configuration), help="Build configuration"
    )
    args = parser.parse_args()
    selected_action = args.action
    selected_configuration = args.configuration or Configuration.Release

    actions = {
        Action.CLEAN: remove_build_folder,
        Action.GENERATE: generate_project_files,
        Action.BUILD: lambda: build_project(selected_configuration),
        Action.CLANG_FORMAT: run_clang_format,
        Action.TEST: lambda: run_tests(selected_configuration),
        Action.RUN: lambda: run_benchmarks(selected_configuration),
    }

    if selected_action in actions:
        actions[selected_action]()
    else:
        print(f"Action '{selected_action}' is not implemented.")
