#pragma once

#include <array>
#include <optional>
#include <string>

namespace showcase::sample {
struct Item {
  std::string id, title, description, priority;
  std::optional<double> duration;
};

inline const std::array catalogue{
    Item{"alpha", "Alpha item", "A short, editable work item", "High", 7},
    Item{"beta", "Beta item", "A reusable item with a right descriptor", "Normal", 12},
    Item{"gamma", "Gamma item", "Select with Ctrl or Shift, then drag", "Low", 3},
};

inline const Item newItem{"", "New item", "Created through a one-line callback", "Normal", 7};
inline const Item introduction{"intro", "Pinned introduction", "Fixed rows cannot be removed or dragged", "", std::nullopt};
inline const Item group{"example", "Grouped example", "Expand the copied cards or edit their fields", "", 7};
inline constexpr int groupCopies = 3;
inline constexpr auto groupLabel = "Editable";
} // namespace showcase::sample
