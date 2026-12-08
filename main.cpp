#include <conio.h>
#include <windows.h>

#include "snake.h"

#include <deque>
#include <iostream>

using namespace std;

namespace
{
    const int STEP_DELAY_MS = 150;
    const size_t MAX_PENDING_DIRECTIONS = 2;

    // Отрисовывает поле, не изменяя игровую логику.
    void render(const Game &game, bool gameOverScreen)
    {
        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
        COORD origin = {0, 0};
        SetConsoleCursorPosition(console, origin);

        cout << string(Game::WIDTH + 2, '#') << '\n';
        for (int y = 0; y < Game::HEIGHT; ++y)
        {
            cout << '#';
            for (int x = 0; x < Game::WIDTH; ++x)
            {
                Point cell = {x, y};
                char symbol = ' ';
                if (cell == game.snake().front())
                {
                    symbol = 'O';
                }
                else
                {
                    for (size_t i = 1; i < game.snake().size(); ++i)
                    {
                        if (cell == game.snake()[i])
                        {
                            symbol = 'o';
                            break;
                        }
                    }
                }
                if (cell == game.food())
                {
                    symbol = '*';
                }
                cout << symbol;
            }
            cout << "#\n";
        }
        cout << string(Game::WIDTH + 2, '#') << '\n';
        cout << "Счет: " << game.score() << "                                      \n";

        if (gameOverScreen)
        {
            if (game.won())
            {
                cout << "ПОБЕДА! Поле полностью заполнено.                  \n";
            }
            else
            {
                cout << "ИГРА ОКОНЧЕНА                                    \n";
            }
            cout << "Новая игра: R | Выход: Q или Esc                  \n";
        }
        else
        {
            cout << "Управление: стрелки, WASD или ЦФЫВ | Выход: Q или Esc\n";
            cout << "                                                    \n";
        }
        cout.flush();
    }

    bool decodeDirection(int key, Direction &direction)
    {
        if (key == 0 || key == 224)
        {
            const int arrow = _getch();
            switch (arrow)
            {
            case 72: direction = Direction::Up; return true;
            case 80: direction = Direction::Down; return true;
            case 75: direction = Direction::Left; return true;
            case 77: direction = Direction::Right; return true;
            default: return false;
            }
        }

        // Поддерживает русские ЦФЫВ и UTF-8-коды клавиш.
        if (key == 0xD0 || key == 0xD1)
        {
            const int secondByte = _getch();
            if ((key == 0xD1 && secondByte == 0x86) || (key == 0xD0 && secondByte == 0xA6))
                direction = Direction::Up;
            else if ((key == 0xD1 && secondByte == 0x84) || (key == 0xD0 && secondByte == 0xA4))
                direction = Direction::Left;
            else if ((key == 0xD1 && secondByte == 0x8B) || (key == 0xD0 && secondByte == 0xAB))
                direction = Direction::Down;
            else if (key == 0xD0 && (secondByte == 0xB2 || secondByte == 0x92))
                direction = Direction::Right;
            else
                return false;
            return true;
        }

        switch (key)
        {
        case 'w': case 'W': case 0xD6: case 0xF6: direction = Direction::Up; return true;
        case 's': case 'S': case 0xDB: case 0xFB: direction = Direction::Down; return true;
        case 'a': case 'A': case 0xD4: case 0xF4: direction = Direction::Left; return true;
        case 'd': case 'D': case 0xC2: case 0xE2: direction = Direction::Right; return true;
        default: return false;
        }
    }

    // Считывает ввод целиком и оставляет в очереди максимум два хода.
    void pollGameInput(deque<Direction> &pendingDirections, bool &quit)
    {
        while (_kbhit())
        {
            const int key = _getch();
            if (key == 27 || key == 'q' || key == 'Q')
            {
                quit = true;
                pendingDirections.clear();
                return;
            }

            Direction direction = Direction::Up;
            if (decodeDirection(key, direction) &&
                pendingDirections.size() < MAX_PENDING_DIRECTIONS)
                pendingDirections.push_back(direction);
        }
    }
}

int main()
{
    SetConsoleOutputCP(65001); // Включает вывод UTF-8 в консоль.
    SetConsoleCP(65001);       // Включает ввод UTF-8 из консоли.

    Game game;
    bool quit = false;
    deque<Direction> pendingDirections;
    while (!quit)
    {
        if (game.state() == GameState::Running)
        {
            render(game, false);
            pollGameInput(pendingDirections, quit);
            if (quit)
                continue;
            if (!pendingDirections.empty())
            {
                game.setDirection(pendingDirections.front());
                pendingDirections.pop_front();
            }
            if (game.advance() != GameState::Running)
                pendingDirections.clear();
            Sleep(STEP_DELAY_MS);
        }
        else
        {
            render(game, true);
            while (!quit && game.state() != GameState::Running)
            {
                if (_kbhit())
                {
                    int key = _getch();
                    if (key == 0 || key == 224)
                    {
                        _getch();
                    }
                    else if (key == 27 || key == 'q' || key == 'Q')
                    {
                        quit = true;
                    }
                    else if (key == 'r' || key == 'R')
                    {
                        game.reset();
                        pendingDirections.clear();
                    }
                }
                Sleep(20);
            }
        }
    }
    return 0;
}
