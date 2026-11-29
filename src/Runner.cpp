#include "Runner.h"

#include <algorithm>
#include <cstdlib>
#include <iostream>


namespace fs = std::filesystem;

Runner::Runner(const fs::path& executable_path)
  : application_directory_(executable_path)
    , executable_name_(executable_path.filename().string())
{
}

int Runner::build_and_run(const std::vector<std::string>& arguments)
{
  if (arguments.empty())
  {
    return run_executables(search_executables(BuildType::None));
  }
  if (arguments.size() != 1)
  {
    print_usage();
    return 2;
  }

  if (arguments[0] == "bc")
  {
    build_type_ = BuildType::CMake;
    const int build_result = run_build_cmake();
    std::cout << "build finished with code: " << build_result << std::endl;
    if (build_result != 0)
    {
      return build_result;
    }

    return run_executables(search_executables(build_type_));
  }
  if (arguments[0] == "bm")
  {
    build_type_ = BuildType::Make;
    const int build_result = run_build_make();
    std::cout << "build finished with code: " << build_result << std::endl;
    if (build_result != 0)
    {
      return build_result;
    }

    return run_executables(search_executables(build_type_));
  }

  print_usage();
  return 2;
}

void Runner::print_usage() const
{
  std::cout << "Usage for build: " << executable_name_ << " [bm|bc]" << std::endl;
}

fs::path Runner::cmake_directory() const
{
  return application_directory_ / "build";
}

fs::path Runner::make_directory() const
{
  const fs::path build_directory = cmake_directory();
  bool is_fits =
    fs::is_directory(build_directory) &&
    (fs::exists(build_directory / "Makefile")
      ||
      fs::exists(build_directory / "makefile"));

  if (is_fits) return build_directory;

  return application_directory_;
}

fs::path Runner::executable_directory(const BuildType build_type) const
{
  if (build_type == BuildType::CMake)
  {
    return cmake_directory();
  }
  if (build_type == BuildType::Make)
  {
    return make_directory();
  }
  return application_directory_;
}

std::string Runner::quote(const fs::path& path)
{
  return "\"" + path.string() + "\"";
}

int Runner::run_command(const std::string& command)
{
  std::cout << command << std::endl;
  const int result = std::system(command.c_str());

  if (result != 0)
  {
    std::cout << "Command failed with exit code " << result << std::endl;
  }
  return result;
}

int Runner::run_build_cmake() const
{
  const fs::path source_directory = application_directory_;
  const fs::path build_directory = cmake_directory();

  if (run_command(
    "cmake -S " + quote(source_directory)
    + " -B " + quote(build_directory)) != 0)
  {
    return 1;
  }

  return run_command(
           "cmake --build " + quote(build_directory)
           + " --config Release") == 0
           ? 0
           : 1;
}

int Runner::run_build_make() const
{
  const fs::path build_directory = make_directory();
#ifdef _WIN32
  std::string make_command = "make";
  if (std::system("where mingw-make32 >nul 2>nul") == 0)
  {
    make_command = "mingw-make32";
  }
  else if (std::system("where mingw32-make >nul 2>nul") == 0)
  {
    make_command = "mingw32-make";
  }
  const std::string command =
    "cd /d " + quote(application_directory_)
    + " && " + make_command
    + " -C " + quote(build_directory) + " all";
#else
  const std::string make_command = "make";
  const std::string command =
    "cd " + quote(application_directory_)
    + " && " + make_command
    + " -C " + quote(build_directory) + " all";
#endif
  if (build_directory != application_directory_)
  {
    std::cerr << "Note: make build directory recognized: "
      << build_directory.string() << std::endl;
  }
  return run_command(command);
}

std::vector<std::string> Runner::find_executables(
  const fs::path& directory,
  const std::string& executable_name)
{
  std::vector<std::string> executables;
  if (!fs::is_directory(directory))
  {
    return executables;
  }

  for (const fs::directory_entry& entry : fs::directory_iterator(directory))
  {
    if (entry.is_regular_file()
      && entry.path().extension() == ".exe"
      && entry.path().filename().string() != executable_name)
    {
      executables.push_back(entry.path().filename().string());
    }
  }

  std::ranges::sort(executables);
  return executables;
}

std::vector<std::string> Runner::search_executables(const BuildType build_type) const
{
  const std::string name_to_exclude =
    build_type == BuildType::None ? executable_name_ : "";
  return find_executables(
    executable_directory(build_type),
    name_to_exclude);
}

int Runner::run(const fs::path& directory, const std::string& target)
{
  const fs::path executable = directory / target;
  const std::string command = quote(executable);

  std::cout << target << ":" << std::endl;
  const int result = std::system(command.c_str());

  if (result != 0)
  {
    std::cout
      << "Program " << target
      << " finished with exit code " << result
      << std::endl;
  }
  return result;
}

Runner::UserChoice Runner::ask_user()
{
  std::string answer;

  while (std::cin >> answer)
  {
    if (answer == "y" || answer == "Y")
    {
      return UserChoice::RunAll;
    }
    if (answer == "n" || answer == "N")
    {
      return UserChoice::RunFirst;
    }

    std::cout << "Enter y or n:" << std::endl;
  }
  return UserChoice::Cancel;
}

int Runner::run_executables(const std::vector<std::string>& targets) const
{
  if (targets.empty())
  {
    const fs::path directory = executable_directory(build_type_);
    std::cout << "No .exe files found in "
      << directory.string() << "." << std::endl;
    return 0;
  }

  for (const std::string& target : targets)
  {
    std::cout << target << std::endl;
  }

  const fs::path directory = executable_directory(build_type_);
  if (targets.size() == 1)
  {
    std::cout << "Starting:" << std::endl;
    return run(directory, targets.front()) == 0 ? 0 : 1;
  }

  std::cout
    << "There are " << targets.size()
    << " executables. Start all of them sequentially? (y/n)"
    << std::endl;

  const UserChoice choice = ask_user();
  if (choice == UserChoice::Cancel)
  {
    return 0;
  }

  if (choice == UserChoice::RunAll)
  {
    bool any_failed = false;
    for (const std::string& target : targets)
    {
      if (run(directory, target) != 0)
      {
        any_failed = true;
      }
    }
    return any_failed ? 1 : 0;
  }

  std::cout << "Starting the first one:" << std::endl;
  return run(directory, targets.front()) == 0 ? 0 : 1;
}
