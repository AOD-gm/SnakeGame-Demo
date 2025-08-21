#include "Screen.h"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
const int Width = 1000;
const int Height = 1000;
const int ExtraWidth = 1200;
const int Size = 20;
enum Direction { Up, Down, Left, Right };
Direction dir = Right;
std::vector<sf::Vector2i> snake;
sf::Vector2i food;

void spawnSnake() {
  sf::Vector2i pos;
  do {
    pos.x = rand() % (Width / Size);
    pos.y = rand() % (Height / Size);
  } while (pos == food || pos.x >= Width - 500);
  snake.clear();
  snake.push_back(pos);
}

void spawnFood() {
  do {
    food.x = rand() % Width / Size;
    food.y = rand() % Height / Size;
  } while (std::find(snake.begin(), snake.end(), food) != snake.end());
}
void moveHead() {
  if (dir == Up)
    snake[0].y--;
  else if (dir == Down)
    snake[0].y++;
  else if (dir == Right)
    snake[0].x++;
  else if (dir == Left)
    snake[0].x--;
}

void moveBack() {
  for (int i = snake.size() - 1; i > 0; --i) {
    snake[i] = snake[i - 1];
  }
}

void handleCollide(sf::RenderWindow &window) {
  for (int i = 1; i < snake.size(); i++) {
    if (snake[0] == snake[i])
      window.close();
  }
  if (snake[0].x < 0 || snake[0].x * Size >= Width || snake[0].y < 0 ||
      snake[0].y * Size >= Height)
    window.close();
}
void addTail(float &delay) {
  if (snake[0] == food) {
    snake.push_back(snake.back());
    spawnFood();
    if (delay > 0.03f)
      delay *= 0.98f;
  }
}
void Logic(sf::RenderWindow &window, sf::Clock &clock, float &timer,
           float delay) {
  float time = clock.restart().asSeconds();
  timer += time;
  if (timer > delay) {
    timer = 0;
    moveBack();
    moveHead();
    handleCollide(window);
    addTail(delay);
  }
}

void drawSnake(sf::RenderWindow &window) {
  sf::RectangleShape rect(sf::Vector2f(Size - 2, Size - 2));
  rect.setFillColor(sf::Color::Green);
  for (auto &s : snake) {
    rect.setPosition(s.x * Size, s.y * Size);
    window.draw(rect);
  }
}

void drawFood(sf::RenderWindow &window, bool showFood) {
  sf::CircleShape cir(Size / 2.0f);
  cir.setOrigin(Size / 2.0f, Size / 2.0f);

  if (snake.size() % 5 == 0) {
    cir.setScale(1.5f, 1.5f);
    cir.setFillColor(sf::Color::Yellow);
  } else {
    cir.setFillColor(sf::Color::Red);
  }
  if (showFood) {
    cir.setPosition(food.x * Size + Size / 2.0f, food.y * Size + Size / 2.0f);
    window.draw(cir);
  }
}
void setBackGround(sf::RenderWindow &window) {
  sf::RectangleShape bg(sf::Vector2f(Width, Height));
  bg.setFillColor(sf::Color(30, 30, 30));
  window.draw(bg);

  sf::RectangleShape border;
  border.setSize(sf::Vector2f(Height - 4, Height - 4));
  border.setFillColor(sf::Color::Transparent);
  border.setOutlineThickness(2);
  border.setOutlineColor(sf::Color::White);
  border.setPosition(2, 2);
  window.draw(border);
}
int CalculateScore() { return snake.size(); }
void setScoreBoard(sf::RenderWindow &window) {
  sf::Font font;
  if (!font.loadFromFile(
          "/usr/share/fonts/truetype/liberation/LiberationMono-Bold.ttf"))
    return;
  sf::Text text;
  text.setFont(font);
  text.setString("SCORE: \n" + std::to_string(CalculateScore()));
  text.setCharacterSize(30);
  text.setFillColor(sf::Color::White);
  text.setPosition(ExtraWidth - 200, Height - 100);
  window.draw(text);
}
sf::Clock clocks;
float contTime() {
  float second = clocks.getElapsedTime().asSeconds();
  return second;
}
void setTime(sf::RenderWindow &window) {
  sf::Font font;
  if (!font.loadFromFile(
          "/usr/share/fonts/truetype/liberation/LiberationMono-Bold.ttf"))
    return;
  sf::Text text;
  text.setFont(font);
  std::ostringstream oss;
  oss << std::fixed << std::setprecision(2) << contTime();
  text.setString("Time: \n" + oss.str() + "s");
  text.setCharacterSize(32);
  text.setFillColor(sf::Color::White);
  text.setPosition(ExtraWidth - 200, Height - 950);
  window.draw(text);
}

void Window() {
  sf::RenderWindow window(sf::VideoMode(ExtraWidth, Height), "Snake game");
  sf::Clock clock;
  sf::Clock blinkClock;
  float timer = 0, delay = 0.1f;
  bool showFood = true;
  setScreen(window);
  while (window.isOpen()) {
    sf::Event event;

    while (window.pollEvent(event)) {
      if (event.type == sf::Event::Closed)
        window.close();
      if (event.type == sf::Event::KeyPressed) {
        if ((event.key.code == sf::Keyboard::Up ||
             event.key.code == sf::Keyboard::W) &&
            dir != Down) {
          dir = Up;
        } else if ((event.key.code == sf::Keyboard::Down ||
                    event.key.code == sf::Keyboard::S) &&
                   dir != Up) {
          dir = Down;
        } else if ((event.key.code == sf::Keyboard::Right ||
                    event.key.code == sf::Keyboard::D) &&
                   dir != Left)
          dir = Right;
        else if ((event.key.code == sf::Keyboard::Left ||
                  event.key.code == sf::Keyboard::A) &&
                 dir != Right)
          dir = Left;
      }
    }
    if (blinkClock.getElapsedTime().asSeconds() > 0.5f) {
      showFood = !showFood;
      blinkClock.restart();
    }
    Logic(window, clock, timer, delay);
    window.clear(sf::Color::Black);
    setBackGround(window);
    setScoreBoard(window);
    setTime(window);
    drawSnake(window);
    drawFood(window, showFood);
    window.display();
  }
}
int main() {
  srand(time(0));
  spawnSnake();
  spawnFood();
  Window();
  return 0;
}