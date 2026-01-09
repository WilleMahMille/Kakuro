#include "kakuro.h"
#include "KakuroSolver.h"
#include <iostream>
#include "utils.h"

#ifdef _WIN32
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
    #include <fcntl.h>
#endif

// ignore special characters
#define KEY_IGNORE -1

int getKey() {
#ifdef _WIN32
    int ch = _getch();
    if (ch == 0 || ch == 224) {
        _getch();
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
        ch = KEY_IGNORE;
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
#endif
}

int getNumber() {

  int number;

  if (std::cin >> number) {
    return number;
  }
  else {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return 0;
  }
}


void Kakuro::PrintSelection(int x, int y){

  int xPosition = x * 3;
  int yPosition = y * 2 + 1;



  utils::MoveCursor(xPosition, yPosition);
  std::cout << "\033[33m" << "Yellow Text"  << "\033[0m" << std::endl;

}

void Kakuro::PrintSetupMenu() {

  std::cout << "Setting up board, set the values and use c to confirm board to solve" << std::endl;

  board.PrintBoard(0, 1);


  utils::MoveCursor(0, 3 + 2 * board.GetHeight());

  std::cout << "Keybinds: ";
  std::cout << "w - move up" << std::endl;
  std::cout << "s - move down" << std::endl;
  std::cout << "a - move left" << std::endl;
  std::cout << "d - move right" << std::endl;
  std::cout << "t - cycle tile type" << std::endl;
  std::cout << "v - set vertical value" << std::endl;
  std::cout << "h - set horizontal value" << std::endl;
  std::cout << "q - quit to menu" << std::endl;
  std::cout << "c - confirm board" << std::endl;

}


int Kakuro::SetUpBoard() {

  char keyInput;

  int x = 0, y = 0;
  char confirm;


  while (true) {
    PrintSelection(x, y);
    keyInput = getKey();

    switch (keyInput) {
      case 'q':
      return 0;
      case 'c':
        utils::MoveCursor(0, y * board.GetHeight() + 1 );
        std::cout << "Confirm board? (Y/N) ";
        confirm = getKey();
        if (confirm == 'Y' || confirm == 'y') {
          return 1;
        }
        utils::MoveCursor(0, y * board.GetHeight() + 1 );
        std::cout << "\33[2K";
        break;
      case 'w':
        y--;
        break;
      case 's':
        y++;
        break;
      case 'a':
        x--;
        break;
      case 'd':
        x++;
        break;
        case 'v':

        break;
        case 'h':

        break;

      default:
        break;
    }
  }
}

void Kakuro::Solve() {
  KakuroSolver solver(board);
  solver.Solve();
}
