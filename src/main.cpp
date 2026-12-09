#include <memory>
#include <string>
#include <vector>

#include "mono_vo/mono_vo.hpp"

int main(int argc, char * argv[])
{
  // ROS requires an absolute namespace before the node constructor runs.
  // Accept the shorthand "--ros-args -r __ns:=drone0" for this executable.
  std::vector<std::string> arguments(argv, argv + argc);
  const std::string namespace_prefix = "__ns:=";
  bool ros_arguments = false;
  bool remap_next = false;
  for (int i = 1; i < argc; ++i) {
    auto & argument = arguments[i];
    if (argument == "--ros-args") {
      ros_arguments = true;
      remap_next = false;
    } else if (ros_arguments && argument == "--") {
      ros_arguments = false;
      remap_next = false;
    } else if (ros_arguments && remap_next) {
      if (argument.compare(0, namespace_prefix.size(), namespace_prefix) == 0 &&
        argument.size() > namespace_prefix.size() && argument[namespace_prefix.size()] != '/')
      {
        argument.insert(namespace_prefix.size(), "/");
      }
      remap_next = false;
    } else if (ros_arguments) {
      remap_next = argument == "-r" || argument == "--remap";
    }
  }

  std::vector<const char *> normalized_argv;
  normalized_argv.reserve(arguments.size() + 1);
  for (const auto & argument : arguments) {
    normalized_argv.push_back(argument.c_str());
  }
  normalized_argv.push_back(nullptr);

  rclcpp::init(argc, normalized_argv.data());
  rclcpp::spin(std::make_shared<mono_vo::MonoVO>(rclcpp::NodeOptions{}));
  rclcpp::shutdown();
  return 0;
}
