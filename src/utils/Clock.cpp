#include "kernelscope/utils/Clock.h"

namespace kernelscope::utils {

std::chrono::steady_clock::time_point SystemClock::now() const {
  return std::chrono::steady_clock::now();
}

}  // namespace kernelscope::utils
