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


void Init() {
  offCannonicalMod(); // убираем возможность печатать и тд, и даем возможность это обрабатывать
  std::cout << "\033[?25l" << std::flush; // убираем видимость курсора
  // curl_global_init(CURL_GLOBAL_DEFAULT); // Вызван глобальный запуск libcurl:
  
}


void Close() {
  std::cout << "\033[?25h" << std::flush; // вернуть курсор перед выходом
}

// Получение ширины,высоты и перемножение этого в переменной
int terminalWidth  = NsystemInt("tput cols");
int terminalHeight = NsystemInt("tput lines");
std::string sum(terminalWidth * terminalHeight, ' ');

int main () {
  Init();

  c << "Загрузка системы...\n" << f
  c << "Подключение к сети TOR: " << f
  str Ip = Nsystem( 
    "curl -s --proxy socks5h://127.0.0.1:9050 "
    "https://check.torproject.org/api/ip | jq -r '.IP'"
  );
  c << "\033[32mПОДКЛЮЧЕННО\n" << END << f
  c << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n" << f
  c << "Нажмите любую клавишу для продолжения" << f char key = getchar();

  

  while (true) {
    // Получение ширины,высоты и перемножение этого в переменной
    terminalWidth  = NsystemInt("tput cols");
    terminalHeight = NsystemInt("tput lines");
    str sum(terminalWidth * terminalHeight, ' ');
    // ставим курсор в начало экрана
    std::cout << "\033[H" << std::flush;
    // очищяем терминал
    std::cout << /*"\033[48;5;136m" <<*/ sum << END << std::flush;
    CLEAR



    // Показ tor ip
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


  Close();
}

// - A — вверх
// - B — вниз
// - C — вправо
// - D — влево






// std::cout << "\033[H" << std::flush;
// c << "Парсим.." << f;
// std::cout << "\033[6D" << std::flush;
// int USDtoRUB = NsystemInt("curl -s https://www.cbr-xml-daily.ru/daily_json.js | jq '.Valute.USD.Value'");
// if (USDtoRUB == 0)
//   std::cout << "ERROR" << std::flush;
// else
//   std::cout << "\033[H" << std::flush;
// c << "        " << f;
// std::cout << "\033[H" << std::flush;
// std::cout << "USD: " << USDtoRUB << std::flush;
// std::cout << "\033[H" << std::flush;
//
// CLEAR
// // c << Ip << f
