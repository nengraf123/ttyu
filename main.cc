#include <cstdlib>
#include <ostream>
#include <string>
#include <iostream>
#include <unistd.h>
#include <cmath>
#include <thread>
#include <sys/ioctl.h>
#include <poll.h>
#include <cstdio>

// для асинхрона c запросами
#include <curl/curl.h>
#include <nlohmann/json.hpp>

// Для обычного асинхрона
#include <uv.h>
 // Другой асинхрон
#include <future>
#include <chrono>


#include "h/MySystem.hpp"
#include "h/offCanonicalMod.hpp"
#include "h/voprositelnoe_okno.hpp"


#define END "\033[0m"
#define c std::cout
#define f std::flush;
#define CLEAR std::cout << "\033[H" << std::flush;
#define tor " --proxy socks5h://127.0.0.1:9050 "
#define str std::string



class ttyu {
public:
  void loop() {
    ttyu::Init();

    int a1=20, a2=20;
    int b1=35, b2=35;
    int c1=40, c2=15;

    const double cx = (a1 + b1 + c1) / 3.0;
    const double cy = (a2 + b2 + c2) / 3.0;
    double angle = 0.0;

      const double angularSpeed = 1.0;auto last = std::chrono::steady_clock::now();
    while(true) {
      auto frameStart = std::chrono::steady_clock::now();
      double dt = std::chrono::duration<double>(frameStart - last).count();
      last = frameStart;
      if (dt > 0.05) dt = 0.05;
      angle += angularSpeed * dt;


      str sum = background();


      const double cosA = std::cos(angle);
      const double sinA = std::sin(angle);

      int ra1, ra2, rb1, rb2, rc1, rc2;

      rotatePoint(a1, a2, cx, cy, cosA, sinA, ra1, ra2);
      rotatePoint(b1, b2, cx, cy, cosA, sinA, rb1, rb2);
      rotatePoint(c1, c2, cx, cy, cosA, sinA, rc1, rc2);

      frag(sum, ra1, ra2, rb1, rb2);
      frag(sum, rb1, rb2, rc1, rc2);
      frag(sum, rc1, rc2, ra1, ra2);



      CLEAR // ставим курсор в начало экрана
      std::cout << /*"\033[48;5;136m" <<*/ sum << END << std::flush; // очищяем терминал

      if (mouseVisible_ &&
          mousePx_ >= 0 && mousePx_ < terminalWidth &&
          mousePy_ >= 0 && mousePy_ < terminalHeight * 2) {
        const int mouseCellY = mousePy_ / 2;
        std::cout << "\033[" << (mouseCellY + 1) << ';' << (mousePx_ + 1) << 'H'
                  << "\033[92m" << ((mousePy_ & 1) ? "▄" : "▀")
                  << END << std::flush;
      }







      CLEAR
      // str Ip = Nsystem("curl -s ifconfig.me");
      // std::cout << "\033[" << terminalWidth - static_cast<int>(Ip.size()) << "C"
      //   << "\033[33m" << Ip << END << std::flush;

      // блокирует поток, ждёт нажатия printf("Нажата клавиша: %c (code %d)\n", key, key);
      char key = ' ';
      // key = getchar();
      // Выход на q
      if (key == 'q') break;
      // Попытка перезагрузки
      if (key == 'r'){
      };


      // 60 FPS
      auto elapsed = std::chrono::steady_clock::now() - frameStart;
      auto remain = std::chrono::milliseconds(16) -
                    std::chrono::duration_cast<std::chrono::milliseconds>(elapsed);

      int timeout = remain.count() > 0 ? static_cast<int>(remain.count()) : 0;

      pollfd pfd{};
      pfd.fd = STDIN_FILENO;
      pfd.events = POLLIN;

      if (poll(&pfd, 1, timeout) > 0 && (pfd.revents & POLLIN)) {
          char buf[256];
          ssize_t n = ::read(STDIN_FILENO, buf, sizeof(buf));
          if (n > 0) parseInput(buf, static_cast<std::size_t>(n));
      }

      if (quit_) break;
    }
    ttyu::Close();
  }

private:
  void vert(str& sum, int px, int py);
  void frag(str& sum, int x1, int y1, int x2, int y2);
  void rotatePoint(int x, int y,
                   double cx, double cy,
                   double cosA, double sinA,
                   int& rx, int& ry) {
    const double dx = x - cx;
    const double dy = y - cy;

    rx = static_cast<int>(std::lround(cx + dx * cosA - dy * sinA));
    ry = static_cast<int>(std::lround(cy + dx * sinA + dy * cosA));
  }
  void parseInput(const char* data, std::size_t len) {
    input_.append(data, len);

    while (!input_.empty()) {
        if (input_[0] != '\033') {
            if (input_[0] == 'q') quit_ = true;
            input_.erase(0, 1);
            continue;
        }

        if (input_.size() < 3) return;

        if (input_[1] != '[') {
            input_.erase(0, 1);
            continue;
        }

        if (input_[2] == '6' && input_.size() >= 4 && input_[3] == ';') {
            std::size_t end = input_.find('t', 2);
            if (end == str::npos) return;

            int code = 0, h = 0, w = 0;
            if (std::sscanf(input_.c_str() + 2, "%d;%d;%dt",
                            &code, &h, &w) == 3 &&
                code == 6 && h > 0 && w > 0) {
                cellPixelHeight_ = h;
                cellPixelWidth_ = w;
            }

            input_.erase(0, end + 1);
            continue;
        }

        if (input_[2] != '<') {
            std::size_t end = 2;
            while (end < input_.size() &&
                   !(input_[end] >= '@' && input_[end] <= '~')) {
                ++end;
            }
            if (end >= input_.size()) return;
            input_.erase(0, end + 1);
            continue;
        }

        std::size_t end = input_.find_first_of("Mm", 3);
        if (end == str::npos) return;

        int b = 0, x = 0, y = 0;
        char fin = 0;

        if (std::sscanf(input_.c_str() + 3, "%d;%d;%d%c",
                        &b, &x, &y, &fin) == 4) {
        mouseVisible_ = true;

        if (cellPixelWidth_ > 0 && cellPixelHeight_ > 0) {
            const int pixelX = x - 1;
            const int pixelY = y - 1;

            const int cellY = pixelY / cellPixelHeight_;
            const int insideY = pixelY % cellPixelHeight_;

            mousePx_ = pixelX / cellPixelWidth_;
            mousePy_ = cellY * 2 + (insideY * 2 >= cellPixelHeight_ ? 1 : 0);

            mouseX_ = mousePx_;
            mouseY_ = cellY;
        } else {
            mouseX_ = x - 1;
            mouseY_ = y - 1;
            mousePx_ = mouseX_;
            mousePy_ = mouseY_ * 2;
        }

            const int button = b & 3;
            const bool wheel = (b & 64) != 0;

            if (fin == 'm' && button == 0) {
                mouseDown_ = false;
            } else if (fin == 'M' && button == 0 && !wheel) {
                mouseDown_ = true;
            }
        }

        input_.erase(0, end + 1);
    }
  }

  str background() {
    winsize ws{};

    const int fds[] = {STDOUT_FILENO, STDERR_FILENO, STDIN_FILENO};
    bool ok = false;

    for (int fd : fds) {
        if (::ioctl(fd, TIOCGWINSZ, &ws) == 0 &&
            ws.ws_col > 0 && ws.ws_row > 0) {
            ok = true;
            break;
        }
    }

    if (ok) {
        terminalWidth = ws.ws_col;
        terminalHeight = ws.ws_row;
    } else {
        terminalWidth = 80;
        terminalHeight = 24;
    }

    return str(static_cast<std::size_t>(terminalWidth) *
               static_cast<std::size_t>(terminalHeight), ' ');
  }

  void Init() {
    offCannonicalMod(); // убираем возможность печатать и тд, и даем возможность это обрабатывать
    std::cout << "\033[?25l"    // убираем видимость курсора
              << "\033[?1000h"  // нажатия/отпускания
              << "\033[?1002h"  // движение с зажатой кнопкой
              << "\033[?1003h"  // движение в любом случае
              << "\033[?1006h"  // SGR encoding
              << "\033[?1016h"  // пиксельные координаты мыши
              << "\033[16t"     // запрос размера клетки в пикселях
              << std::flush;
  }

  void Close() {
    std::cout << "\033[?1016l"
              << "\033[?1006l"
              << "\033[?1003l"
              << "\033[?1002l"
              << "\033[?1000l"
              << "\033[?25h"
              << std::flush;
  }

  int terminalWidth  = NsystemInt("tput cols");
  int terminalHeight = NsystemInt("tput lines");
  // std::string full = std::string(static_cast<std::size_t>(terminalWidth * terminalHeight), ' ');
  int x=0, y=0;

  int mouseX_ = -1;
  int mouseY_ = -1;
  bool mouseVisible_ = false;
  bool mouseDown_ = false;
  bool quit_ = false;
  str input_;
  int mousePx_ = -1;
  int mousePy_ = -1;
  int cellPixelWidth_ = 0;
  int cellPixelHeight_ = 0;
};

int main() {
  ttyu TTYU;
  TTYU.loop();
}




void ttyu::vert(str& sum, int px, int py) {
    if (terminalWidth <= 0 || terminalHeight <= 0 ||
        px < 0 || py < 0 ||
        px >= terminalWidth || py >= terminalHeight * 2) {
        return;
    }

    const std::size_t targetCell =
        static_cast<std::size_t>((py / 2) * terminalWidth + px);

    const std::size_t n = sum.size();
    const char* s = sum.data();

    std::size_t bytePos = 0;

    for (std::size_t cell = 0; cell < targetCell; ++cell) {
        if (bytePos >= n) return;

        ++bytePos;  // первый байт символа

        while (bytePos < n &&
               (static_cast<unsigned char>(s[bytePos]) & 0xC0) == 0x80) {
            ++bytePos;  // пропускаем UTF-8 continuation bytes
        }
    }

    if (bytePos >= n) return;

    const unsigned char b0 = static_cast<unsigned char>(s[bytePos]);

    std::size_t len = 1;
    bool hasUpper = false;
    bool hasLower = false;

    if (b0 == ' ') {
        // пустая клетка
    } else if (b0 == 0xE2 && bytePos + 2 < n &&
               static_cast<unsigned char>(s[bytePos + 1]) == 0x96) {
        len = 3;

        switch (static_cast<unsigned char>(s[bytePos + 2])) {
            case 0x80:  // ▀
                hasUpper = true;
                break;
            case 0x84:  // ▄
                hasLower = true;
                break;
            case 0x88:  // █
                hasUpper = true;
                hasLower = true;
                break;
            default:
                return;
        }
    } else {
        return;
    }

    if (py & 1) {
        hasLower = true;
    } else {
        hasUpper = true;
    }

    const char* glyph = (hasUpper && hasLower) ? "█" :
                        hasUpper ? "▀" : "▄";

    sum.replace(bytePos, len, glyph);
}




void ttyu::frag(str& sum, int x1, int y1, int x2, int y2) {
    int x = x1;
    int y = y1;

    const int dx = std::abs(x2 - x1);
    const int sx = (x1 < x2) ? 1 : -1;

    const int dy = -std::abs(y2 - y1);
    const int sy = (y1 < y2) ? 1 : -1;

    int err = dx + dy;

    while (true) {
        vert(sum, x, y);

        if (x == x2 && y == y2) break;

        const int e2 = 2 * err;

        if (e2 >= dy) {
            err += dy;
            x += sx;
        }

        if (e2 <= dx) {
            err += dx;
            y += sy;
        }
    }
}
