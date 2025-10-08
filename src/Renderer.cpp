#include "Renderer.h"
#include <iostream>

void Renderer::print(const std::string &msg, bool newLine) const {
  if (newLine)
    std::cout << msg << std::endl;
  else
    std::cout << msg;
}

void Renderer::clear() const {
  // ANSI escape code para limpiar pantalla
  std::cout << "\033[2J\033[1;1H";
}