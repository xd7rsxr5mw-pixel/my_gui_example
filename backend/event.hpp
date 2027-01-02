#pragma once

#include <cstddef>
#include <functional>
#include <map>
#include <memory>
#include <utility>

namespace showcase::backend {
// A single-thread event for the sample generator. The returned function disconnects one listener.
template <class... Args> class Event {
  using Callback = std::function<void(Args...)>;
  using Receivers = std::map<std::size_t, Callback>;
  std::shared_ptr<Receivers> receivers = std::make_shared<Receivers>();
  std::size_t next = 0;

public:
  std::function<void()> subscribe(Callback receive) {
    const auto id = ++next;
    receivers->emplace(id, std::move(receive));
    return [weak = std::weak_ptr(receivers), id] {
      if (auto active = weak.lock())
        active->erase(id);
    };
  }

  void notify(Args... args) const {
    // A listener can unsubscribe during delivery.
    const auto snapshot = *receivers;
    for (const auto &[id, receive] : snapshot)
      if (receivers->contains(id))
        receive(args...);
  }
};
} // namespace showcase::backend
