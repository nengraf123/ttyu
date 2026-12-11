#include <cstdlib>
#include <ostream>
#include <string>
#include <iostream>
#include <unistd.h>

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
    while(true) {
      str sum = background();
      ttyu::polygon(sum, 20, 20);
      ttyu::polygon(sum, 35, 35);
      ttyu::polygon(sum, 40, 15);
      CLEAR // ставим курсор в начало экрана
      std::cout << /*"\033[48;5;136m" <<*/ sum << END << std::flush; // очищяем терминал
      CLEAR



      str Ip = Nsystem("curl -s ifconfig.me");
      std::cout << "\033[" << terminalWidth - static_cast<int>(Ip.size()) << "C"
                << "\033[33m" << Ip << END << std::flush;






      // блокирует поток, ждёт нажатия printf("Нажата клавиша: %c (code %d)\n", key, key);
      char key = getchar();
      // Выход на q
      if (key == 'q') break;
      // Попытка перезагрузки
      if (key == 'r'){
        Ip = Nsystem( 
            "curl -s --proxy socks5h://127.0.0.1:9050 "
            "https://check.torproject.org/api/ip | jq -r '.IP'"
        );
      };

    }
    ttyu::Close();
  }

private:
  void polygon(str& sum, int px, int py);

  str background() {
    terminalWidth  = NsystemInt("tput cols");
    terminalHeight = NsystemInt("tput lines");
    return str(terminalWidth * terminalHeight, ' ');
  }

  void Init() {
    offCannonicalMod(); // убираем возможность печатать и тд, и даем возможность это обрабатывать
    std::cout << "\033[?25l" << std::flush; // убираем видимость курсора
  }

  void Close() {
    std::cout << "\033[?25h" << std::flush; // вернуть курсор перед выходом
  }

  int terminalWidth  = NsystemInt("tput cols");
  int terminalHeight = NsystemInt("tput lines");
  // std::string full = std::string(static_cast<std::size_t>(terminalWidth * terminalHeight), ' ');
  int x=0, y=0;
};

int main() {
  ttyu TTYU;
  TTYU.loop();
}




void ttyu::polygon(str& sum, int px, int py) {
    // const int px = 20;
    // const int py = 20;  // логический пиксель: 0 — верх, 1 — низ той же терминальной клетки

    const int logicalHeight = terminalHeight * 2;

    if (terminalWidth <= 0 || terminalHeight <= 0 ||
        px < 0 || py < 0 || px >= terminalWidth || py >= logicalHeight) {
        return;
    }

    const std::size_t targetCell =
        static_cast<std::size_t>((py / 2) * terminalWidth + px);

    const bool wantLower = (py % 2 != 0);

    auto utf8Len = [](unsigned char lead) -> std::size_t {
        if ((lead & 0x80) == 0x00) return 1;
        if ((lead & 0xE0) == 0xC0) return 2;
        if ((lead & 0xF0) == 0xE0) return 3;
        if ((lead & 0xF8) == 0xF0) return 4;
        return 1;
    };

    std::size_t bytePos = 0;
    std::size_t cell = 0;

    while (cell < targetCell) {
        if (bytePos >= sum.size()) return;

        std::size_t len = utf8Len(static_cast<unsigned char>(sum[bytePos]));
        if (bytePos + len > sum.size()) return;

        bytePos += len;
        ++cell;
    }

    if (bytePos >= sum.size()) return;

    std::size_t len = utf8Len(static_cast<unsigned char>(sum[bytePos]));
    if (bytePos + len > sum.size()) return;

    str current = sum.substr(bytePos, len);

    bool hasUpper = false;
    bool hasLower = false;

    if (current == "▀") {
        hasUpper = true;
    } else if (current == "▄") {
        hasLower = true;
    } else if (current == "█") {
        hasUpper = true;
        hasLower = true;
    } else if (current != " ") {
        return;
    }

    if (wantLower) {
        hasLower = true;
    } else {
        hasUpper = true;
    }

    const char* glyph = (hasUpper && hasLower) ? "█" :
                        hasUpper ? "▀" : "▄";

    sum.replace(bytePos, len, glyph);
}





