#ifndef GUFO_CORE_REASONING_HPP_
#define GUFO_CORE_REASONING_HPP_

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace gufo {

/// Provider-neutral reasoning levels accepted by the HTTP and CLI surfaces.
///
/// Model formatters map these levels onto their native, smaller effort sets.
enum class ReasoningEffort : std::uint8_t {
  kMinimal,
  kLow,
  kMedium,
  kHigh,
  kXHigh,
  kMax,
};

struct ReasoningOptions {
  std::optional<bool> enabled;
  std::optional<ReasoningEffort> effort;
  std::optional<bool> preserve_thinking;
  /// Reasoning tokens before the end of thinking is forced (#266).
  std::optional<std::size_t> budget_tokens;
};

/// `--reasoning-budget-by-effort`: the reasoning budget of a request that
/// set none, as a share of its output limit by effort. The shares are
/// OpenRouter's (max and xhigh 95%, high 80%, medium 50%, low 20%, minimal
/// 10%) scaled so that max is half the limit, leaving the other half for the
/// answer: max 50%, xhigh 45%, high 40%, medium 25%, low 10%, minimal 5%. A
/// request without an effort counts as medium. The budget is at least 1024
/// tokens, but never more than half the limit.
[[nodiscard]] constexpr std::size_t ReasoningBudgetForEffort(
    std::optional<ReasoningEffort> effort, std::size_t output_limit) {
  std::size_t percent = 25;
  if (effort) {
    switch (*effort) {
      case ReasoningEffort::kMinimal: percent = 5; break;
      case ReasoningEffort::kLow: percent = 10; break;
      case ReasoningEffort::kMedium: percent = 25; break;
      case ReasoningEffort::kHigh: percent = 40; break;
      case ReasoningEffort::kXHigh: percent = 45; break;
      case ReasoningEffort::kMax: percent = 50; break;
    }
  }
  const std::size_t half = output_limit / 2;
  return std::min(half, std::max<std::size_t>(output_limit * percent / 100, 1024));
}

}  // namespace gufo

#endif  // GUFO_CORE_REASONING_HPP_
