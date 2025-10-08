#ifndef RENDERER_H
#define RENDERER_H

#include <string>

class Renderer {
public:
  void print(const std::string &msg, bool newLine = true) const;
  void clear() const;
};

#endif // RENDERER_H