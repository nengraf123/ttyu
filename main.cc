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
  void Init() {
    offCannonicalMod(); // убираем возможность печатать и тд, и даем возможность это обрабатывать
    std::cout << "\033[?25l" << std::flush; // убираем видимость курсора
  }

  void Close() {
    std::cout << "\033[?25h" << std::flush; // вернуть курсор перед выходом
  }

  void loop() {
    ttyu::Init();
    while(true) {
      // Получение ширины,высоты и перемножение этого в переменной
      terminalWidth  = NsystemInt("tput cols");
      terminalHeight = NsystemInt("tput lines");
      str sum(terminalWidth * terminalHeight, ' ');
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

  void polygon() {
    c << "hello" << f
    while(true){};
  }
private:
  int terminalWidth  = NsystemInt("tput cols");
  int terminalHeight = NsystemInt("tput lines");
  std::string full = std::string(static_cast<std::size_t>(terminalWidth * terminalHeight), ' ');
};

int main() {
  ttyu TTYU;
  TTYU.loop();
}




