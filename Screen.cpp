#include "Screen.h"
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Mouse.hpp>

void setScreen(sf::RenderWindow &window) {
  sf::Event event;
  sf::RectangleShape rect1(sf::Vector2f(200, 60));
  sf::RectangleShape rect2;
  sf::RectangleShape rect3;
  sf::Font font;
  sf::Text text1;
  sf::Text text2;
  sf::Text text3;
  if (!font.loadFromFile(
          "/usr/share/fonts/truetype/liberation/LiberationMono-Bold.ttf"))
    return;
  sf::FloatRect text1rect = text1.getGlobalBounds();
  text1.setFont(font);
  text1.setString("Welcome to my game");
  text1.setCharacterSize(32);
  text1.setFillColor(sf::Color::White);
  text1.setOrigin(text1rect.width + text1rect.left / 2.0f,
                  text1rect.top + text1rect.height / 2.0f);
  text1.setPosition(400, 300);

  rect1.setPosition(500, 350);
  rect1.setFillColor(sf::Color::Blue);

  sf::FloatRect ButtonStart=text2.getGlobalBounds();
  text2.setFont(font);
  text2.setString("Start Game");
  text2.setCharacterSize(24);
  text2.setOrigin(text1rect.width + text1rect.left / 2.0f,
                  text1rect.top + text1rect.height / 2.0f);
  text2.setFillColor(sf::Color::White);
  text2.setPosition(500, 365);

  while (window.isOpen()) {
    while (window.pollEvent(event)) {
      if (event.type == sf::Event::Closed)
        window.close();

      if (event.type == sf::Event::MouseButtonPressed &&
          event.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        if (rect1.getGlobalBounds().contains((float)mousePos.x,
                                             (float)mousePos.y)) {
          return;
        }
      }
    }
    window.clear();
    window.draw(text1);
    window.draw(text2);
    window.display();
  }
}