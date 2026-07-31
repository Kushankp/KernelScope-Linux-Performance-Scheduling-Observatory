#include "kernelscope/report/ReportWriter.h"

#include "kernelscope/analysis/SystemAnalyzer.h"

#include <sstream>

namespace kernelscope::report {

std::string write_snapshot_json(const core::MetricSnapshot& snapshot) {
  std::ostringstream output;
  output << "{"
         << "\"cpu_total_jiffies\":" << core::cpu_total_jiffies(snapshot.aggregate_cpu) << ","
         << "\"context_switches\":" << snapshot.context_switches << ","
         << "\"processes_created\":" << snapshot.processes_created << ","
         << "\"load_1m\":" << snapshot.load.one_minute << ","
         << "\"memory_utilization_percent\":"
         << core::memory_utilization_percent(snapshot.memory) << ","
         << "\"network_interfaces\":" << snapshot.network_interfaces.size() << "}";
  return output.str();
}

std::string write_snapshot_csv(const core::MetricSnapshot& snapshot) {
  std::ostringstream output;
  output << "cpu_total_jiffies,context_switches,processes_created,load_1m,"
            "memory_utilization_percent,network_interfaces\n"
         << core::cpu_total_jiffies(snapshot.aggregate_cpu) << ',' << snapshot.context_switches
         << ',' << snapshot.processes_created << ',' << snapshot.load.one_minute << ','
         << core::memory_utilization_percent(snapshot.memory) << ','
         << snapshot.network_interfaces.size() << '\n';
  return output.str();
}

std::string write_markdown_summary(const core::MetricSnapshot& snapshot,
                                   const std::vector<alerts::Alert>& alerts) {
  std::ostringstream output;
  output << "# KernelScope Summary\n\n"
         << "- CPU jiffies: " << core::cpu_total_jiffies(snapshot.aggregate_cpu) << '\n'
         << "- Context switches: " << snapshot.context_switches << '\n'
         << "- Memory utilization: " << core::memory_utilization_percent(snapshot.memory)
         << "%\n"
         << "- Alerts: " << alerts.size() << "\n\n";
  for (const auto& alert : alerts) {
    output << "## " << analysis::to_string(alert.severity) << ": " << alert.title << "\n\n"
           << alert.detail << "\n\n";
  }
  return output.str();
}

}  // namespace kernelscope::report
