#include "Runner.h"

#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

int main(const int argc, char* argv[])
{
  const fs::path path = fs::current_path();
  Runner runner(path);

  std::vector<std::string> arguments;
  for (int index = 1; index < argc; ++index)
  {
    arguments.emplace_back(argv[index]);

    if (static_cast<std::string>(argv[index]) == "p")
    {
      std::cout << path << std::endl;
    }
  }

  return runner.build_and_run(arguments);
}
