#pragma once

#include <string>
#include <unordered_map>
#include <vector>

namespace kernelscope::plugin {

struct PluginDescriptor final {
  std::string name;
  std::string version;
  std::string capability;
};

class PluginRegistry final {
 public:
  bool register_plugin(PluginDescriptor descriptor);
  [[nodiscard]] std::vector<PluginDescriptor> list() const;
  [[nodiscard]] bool contains(const std::string& name) const;

 private:
  std::unordered_map<std::string, PluginDescriptor> plugins_;
};

}  // namespace kernelscope::plugin
