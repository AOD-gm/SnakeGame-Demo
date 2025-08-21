#include <SFML/Graphics.hpp>
#include <SFML/Graphics/RenderStates.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <streambuf>
#include <vector>

const int WIDTH = 800;
const int Height = 600;
const int SIZE = 20;

enum Direction { Up, Down, Left, Right };
Direction dir = Right;

std::vector<sf::Vector2i> snake = {{5, 5}, {4, 5}, {3, 5}};
sf::Vector2i food = {10, 10};
void spawnFood() {
  do {
    food.x = rand() % (WIDTH / SIZE);
    food.y = rand() % (Height / SIZE);
  } while (std::find(snake.begin(), snake.end(), food) != snake.end());
}

int main() {
  sf::RenderWindow window(sf::VideoMode(WIDTH , Height),
                          "Snake Game");
  sf::Clock clock;
  float timer = 0, delay = 0.1f;

  while (window.isOpen()) {
    sf::Event event;
    float time = clock.restart().asSeconds();
    timer += time;
    while (window.pollEvent(event)) {
      if (event.type == sf::Event::Closed) {
        window.close();
      }
      if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Up && dir != Down) {
          dir = Up;
        } else if (event.key.code == sf::Keyboard::Down && dir != Up) {
          dir = Down;
        } else if (event.key.code == sf::Keyboard::Right && dir != Left) {
          dir = Right;
        } else if (event.key.code == sf::Keyboard::Left && dir != Right) {
          dir = Left;
        }
      }
    }
    if (timer > delay) {
      timer = 0;

      // Tạo biến lưu vị trí đầu cũ
      sf::Vector2i prevHead = snake[0];

      // Di chuyển đầu
      if (dir == Up)
        snake[0].y--;
      else if (dir == Down)
        snake[0].y++;
      else if (dir == Left)
        snake[0].x--;
      else if (dir == Right)
        snake[0].x++;

      // Kiểm tra va chạm với thân
      for (size_t i = 1; i < snake.size(); i++) {
        if (snake[0] == snake[i]) {
          window.close(); // Rắn tự cắn
        }
      }

      // Kiểm tra va chạm tường
      if (snake[0].x < 0 || snake[0].x >= WIDTH || snake[0].y < 0 ||
          snake[0].y >= Height) {
        window.close(); // Đâm tường
      }

      // Di chuyển thân rắn (từ cuối về đầu)
      for (int i = snake.size() - 1; i > 0; --i) {
        snake[i] = snake[i - 1];
      }

      // Cập nhật đốt thứ 1 thành vị trí đầu cũ
      if (snake.size() > 1) {
        snake[1] = prevHead;
      }
      if (snake[0] == food) {
        snake.push_back(snake.back()); // Tăng chiều dài
        spawnFood();                   // Tạo food mới
      }
    }

    window.clear();
    sf::RectangleShape rect(sf::Vector2f(SIZE - 2, SIZE - 2));
    rect.setFillColor(sf::Color::Green);
    for (const auto &s : snake) {
      rect.setPosition(s.x * SIZE, s.y * SIZE);
      window.draw(rect);
    }
    rect.setFillColor(sf::Color::Red);
    rect.setPosition(food.x * SIZE, food.y * SIZE);
    window.draw(rect);
    window.display();
  }
  return 0;
}