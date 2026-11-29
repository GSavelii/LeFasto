#include "Runner.h"

#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

int main(const int argc, char* argv[])
{
  fs::path x = fs::current_path();
  Runner runner(x);


  std::vector<std::string> arguments;
  for (int index = 1; index < argc; ++index)
  {
    arguments.emplace_back(argv[index]);

    if (static_cast<std::string>(argv[index]) == "p")
    {
      std::cout << x << std::endl;
    }
  }

  return runner.build_and_run(arguments);
}
