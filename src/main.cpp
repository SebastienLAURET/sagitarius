#include <SFML/Graphics.hpp>
#include <list>
#include <unistd.h>
#include "game_conf.hpp"
#include "Univairse.hpp"

int main()
{
  sf::RenderWindow        window(sf::VideoMode(1600, 900), "SFML works!");
  Univairse               univairse;
  bool                    goLeft = false;
  bool                    goRight = false;

  window.setFramerateLimit(WINDOW_FPS);
  window.setKeyRepeatEnabled(false);
  while (window.isOpen()) {
    sf::Event event;
    while (window.pollEvent(event)) {
      if (event.type == sf::Event::Closed) {
        window.close();
      } else if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Left) {
          goLeft = true;
        }
        if (event.key.code == sf::Keyboard::Right) {
          goRight = true;
        }
      } else if (event.type == sf::Event::KeyReleased) {
        if (event.key.code == sf::Keyboard::Left) {
          goLeft = false;
        }
        if (event.key.code == sf::Keyboard::Right) {
          goRight = false;
        }
      } else if (event.type == sf::Event::LostFocus) {
        goLeft = false;
        goRight = false;
      } else if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
          univairse.playerActiveViewFinder(event.mouseButton.x, event.mouseButton.y);
        }
      } else if (event.type == sf::Event::MouseMoved && univairse.isViewFinderActive()) {
        univairse.playerUpdateViewFinder(event.mouseMove.x, event.mouseMove.y);
      } else if (event.type == sf::Event::MouseButtonReleased) {
        if (event.mouseButton.button == sf::Mouse::Left) {
          univairse.playerShoot();
        }
      }
    }
    if (goLeft) {
      univairse.playerMoveLeft();
    }
    if (goRight) {
      univairse.playerMoveRight();
    }
    univairse.updateArrow();
    window.clear();
    for (auto drawableElem: univairse.getDrawableObject()) {
      window.draw(*drawableElem);
    }
    window.display();
  }
  return 0;
}
