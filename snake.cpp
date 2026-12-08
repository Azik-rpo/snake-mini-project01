#include "snake.h"

#include <algorithm>
#include <ctime>
#include <vector>

using namespace std;

const int Game::WIDTH;
const int Game::HEIGHT;

bool Point::operator==(const Point &other) const
{
    return x == other.x && y == other.y;
}

Game::Game() : random_(static_cast<unsigned int>(time(nullptr)))
{
    reset();
}

void Game::reset()
{
    snake_.clear();
    snake_.push_back({WIDTH / 2, HEIGHT / 2});
    snake_.push_back({WIDTH / 2 - 1, HEIGHT / 2});
    snake_.push_back({WIDTH / 2 - 2, HEIGHT / 2});
    direction_ = Direction::Right;
    score_ = 0;
    state_ = GameState::Running;
    changedDirectionThisStep_ = false;
    if (!placeFood())
    {
        state_ = GameState::Won;
    }
}

void Game::setDirection(Direction direction)
{
    if (state_ != GameState::Running || changedDirectionThisStep_)
    {
        return;
    }

    // Запрещает разворот на 180 градусов и второй поворот за один шаг.
    const bool opposite =
        (direction_ == Direction::Up && direction == Direction::Down) ||
        (direction_ == Direction::Down && direction == Direction::Up) ||
        (direction_ == Direction::Left && direction == Direction::Right) ||
        (direction_ == Direction::Right && direction == Direction::Left);

    if (!opposite && direction != direction_)
    {
        direction_ = direction;
        changedDirectionThisStep_ = true;
    }
}

GameState Game::advance()
{
    if (state_ != GameState::Running)
    {
        return state_;
    }
    changedDirectionThisStep_ = false;

    Point next = snake_.front();
    switch (direction_)
    {
    case Direction::Up:
        --next.y;
        break;
    case Direction::Down:
        ++next.y;
        break;
    case Direction::Left:
        --next.x;
        break;
    case Direction::Right:
        ++next.x;
        break;
    }

    // Проверяет границы до проверки тела змейки.
    if (next.x < 0 || next.x >= WIDTH || next.y < 0 || next.y >= HEIGHT)
    {
        state_ = GameState::GameOver;
        return state_;
    }

    const bool eating = next == food_;
    // Без еды хвост освобождает клетку, поэтому входить в неё разрешено.
    const size_t checkedLength = snake_.size() - (eating ? 0U : 1U);
    for (size_t i = 0; i < checkedLength; ++i)
    {
        if (snake_[i] == next)
        {
            state_ = GameState::GameOver;
            return state_;
        }
    }

    snake_.push_front(next);
    if (eating)
    {
        score_ += 10;
        if (!placeFood())
        {
            state_ = GameState::Won;
            return state_;
        }
    }
    else
    {
        snake_.pop_back();
    }
    return state_;
}

const deque<Point> &Game::snake() const { return snake_; }
Point Game::food() const { return food_; }
int Game::score() const { return score_; }
Direction Game::direction() const { return direction_; }
GameState Game::state() const { return state_; }
bool Game::won() const { return state_ == GameState::Won; }

bool Game::contains(Point point) const
{
    return find(snake_.begin(), snake_.end(), point) != snake_.end();
}

bool Game::placeFood()
{
    // Выбирает еду из свободных клеток и не ищет её бесконечно на полном поле.
    vector<Point> emptyCells;
    for (int y = 0; y < HEIGHT; ++y)
    {
        for (int x = 0; x < WIDTH; ++x)
        {
            Point cell = {x, y};
            if (!contains(cell))
            {
                emptyCells.push_back(cell);
            }
        }
    }
    if (emptyCells.empty())
    {
        return false;
    }

    uniform_int_distribution<size_t> choose(0, emptyCells.size() - 1);
    food_ = emptyCells[choose(random_)];
    return true;
}
