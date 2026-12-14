#pragma once

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <ostream>
#include <poll.h>
#include <string>
#include <sys/ioctl.h>
#include <thread>
#include <unistd.h>
#include <chrono>
#include <cstddef>
#include <string>


#include "h/offCanonicalMod.hpp"
#include "h/MySystem.hpp"
#include "h/voprositelnoe_okno.hpp"

#define END "\033[0m"
#define c std::cout
#define f std::flush;
#define CLEAR std::cout << "\033[H" << std::flush;
#define tor " --proxy socks5h://127.0.0.1:9050 "
#define str std::string

