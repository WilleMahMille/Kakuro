#include "utils.h"
#ifdef _WIN32
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
    #include <fcntl.h>
#endif

#define KEY_IGNORE -1

int utils::GetKey() {
#ifdef _WIN32
    int ch = _getch();
    if (ch == 0 || ch == 224) {
        _getch();
        // Ignore special characters
        return KEY_IGNORE;
    }
    return ch;
#else
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    int ch = getchar();

    if (ch == 27) {
        int oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
        fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
        while (getchar() != EOF);

        fcntl(STDIN_FILENO, F_SETFL, oldf);
        // Ignore special characters
        ch = KEY_IGNORE;
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
#endif
}


int utils::GetNumber(int minValue, int maxValue) {

  int number;

  if (std::cin >> number) {
    if (number >= minValue && number <= maxValue)
    return number;
  }
  else {
    // not a number
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }
  return INT_MIN;
}
