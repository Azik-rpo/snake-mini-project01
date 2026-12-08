#pragma once

#include <deque>
#include <random>

using namespace std;

// Хранит координаты одной клетки игрового поля.
struct Point
{
    int x = 0;
    int y = 0;

    bool operator==(const Point &other) const;
};

enum class Direction
{
    Up,
    Down,
    Left,
    Right
};
enum class GameState
{
    Running,
    GameOver,
    Won
};

// Хранит состояние и правила игры отдельно от клавиатуры и отрисовки.
class Game
{
public:
    static const int WIDTH = 40;
    static const int HEIGHT = 20;

    Game();

    void reset();
    void setDirection(Direction direction);
    GameState advance();

    const deque<Point> &snake() const;
    Point food() const;
    int score() const;
    Direction direction() const;
    GameState state() const;
    bool won() const;

private:
    deque<Point> snake_;
    Point food_;
    Direction direction_ = Direction::Right;
    GameState state_ = GameState::Running;
    int score_ = 0;
    bool changedDirectionThisStep_ = false;
    mt19937 random_;

    bool contains(Point point) const;
    bool placeFood();
};
