#pragma once

#include <filesystem>
#include <string>
#include <vector>

class Runner
{
public:
  explicit Runner(const std::filesystem::path& executable_path);
  int build_and_run(const std::vector<std::string>& arguments);

private:
  enum class BuildType
  {
    None,
    CMake,
    Make
  };

  enum class UserChoice
  {
    RunAll,
    RunFirst,
    Cancel
  };

  std::filesystem::path application_directory_;
  std::string executable_name_;
  BuildType build_type_ = BuildType::None;

  void print_usage() const;
  [[nodiscard]] std::filesystem::path cmake_directory() const;
  [[nodiscard]] std::filesystem::path make_directory() const;
  [[nodiscard]] std::filesystem::path executable_directory(BuildType build_type) const;
  static std::string quote(const std::filesystem::path& path);
  static int run_command(const std::string& command);
  [[nodiscard]] int run_build_cmake() const;
  [[nodiscard]] int run_build_make() const;
  static std::vector<std::string> find_executables(
    const std::filesystem::path& directory,
    const std::string& executable_name);
  [[nodiscard]] std::vector<std::string> search_executables(BuildType build_type) const;
  static int run(const std::filesystem::path& directory, const std::string& target);
  static UserChoice ask_user();
  int run_executables(const std::vector<std::string>& targets) const;
};
