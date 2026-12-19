#include "bsp/board.hpp"

// ESP-IDF calls app_main using C naming, so extern "C" is required.
extern "C" void app_main()
{
    bsp::Board::log_info();
}
