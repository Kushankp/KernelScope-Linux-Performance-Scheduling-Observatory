#include "kernelscope/plugin/PluginRegistry.h"

#include <utility>

namespace kernelscope::plugin {

bool PluginRegistry::register_plugin(PluginDescriptor descriptor) {
  const auto [_, inserted] = plugins_.emplace(descriptor.name, std::move(descriptor));
  return inserted;
}

std::vector<PluginDescriptor> PluginRegistry::list() const {
  std::vector<PluginDescriptor> descriptors;
  descriptors.reserve(plugins_.size());
  for (const auto& [_, descriptor] : plugins_) {
    descriptors.push_back(descriptor);
  }
  return descriptors;
}

bool PluginRegistry::contains(const std::string& name) const {
  return plugins_.find(name) != plugins_.end();
}

}  // namespace kernelscope::plugin
