#include "ttyu.hpp"

void ttyu::loop() {
  ttyu::Init();

  while (true) {
    CLEAR; // ставим курсор в начало экрана

    std::cout << /*"\033[48;5;136m" <<*/ sum << END
              << std::flush; // очищяем терминал

    if (mouseVisible_ && mousePx_ >= 0 && mousePx_ < terminalWidth &&
        mousePy_ >= 0 && mousePy_ < terminalHeight * 2) {
      const int mouseCellY = mousePy_ / 2;
      std::cout << "\033[" << (mouseCellY + 1) << ';' << (mousePx_ + 1) << 'H'
                << "\033[92m" << ((mousePy_ & 1) ? "▄" : "▀") << END
                << std::flush;
    }

    CLEAR;
  };

  // 60 FPS
}
ttyu::Close();
}
