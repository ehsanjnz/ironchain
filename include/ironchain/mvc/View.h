#pragma once

namespace ironchain::mvc {
class View {
public:
  virtual ~View() = default;
  virtual void render() = 0;
};
} // namespace ironchain::mvc
