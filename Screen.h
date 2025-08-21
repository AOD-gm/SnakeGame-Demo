#ifndef SCREEN_H
#define SCREEN_H

#include <SFML/Graphics/RenderWindow.hpp>
#include<iostream>
#include<SFML/Graphics.hpp>

const int Widths=1200;
const int Heights=1000;
const int Sizes=20;
void setScreen(sf::RenderWindow& window);
void setButton(sf::RenderWindow& window);
#endif