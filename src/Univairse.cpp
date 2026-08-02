#include "Univairse.hpp"

Univairse::Univairse() {
  initPlanets();
}

bool Univairse::isViewFinderActive() const {
  return _vFinder != NULL;
}

Player& Univairse::getActualPlayer() const {
  return *_players[_indexPlayers];
}

void Univairse::playerMoveLeft() {
  getActualPlayer().goLeft();
}

void Univairse::playerMoveRight() {
  getActualPlayer().goRight();
}

void Univairse::playerActiveViewFinder(int x, int y) {
  _vFinder = new ViewFinder(x, y, getActualPlayer());
}

void Univairse::playerUpdateViewFinder(int x, int y) {
  _vFinder->update(x, y);
}

void Univairse::playerCancelViewFinder() {
  deleteViewFinder();
}

void Univairse::playerShoot() {
  if (_vFinder) {
    if (_arrow == NULL) {
      _arrow = _vFinder->shootArrow();
    }
    deleteViewFinder();
  }
}

void Univairse::updateArrow() {
  int step = 0;

  if (_arrow == NULL) {
    return;
  }
  while (step < ARROW_MAX_STEP_PER_UPDATE && _arrow->isStepDue()) {
    sf::Vector2f gravity = calculateGravity(_arrow->getPosition());
    _arrow->applyGravity(gravity);
    _arrow->move();
    step++;
    if (checkCollision()) {
      deleteArrow();
      return;
    }
  }
  if (!_arrow->isAlive()) {
    deleteArrow();
  }
}

bool  Univairse::isArrowAlive() {
  return _arrow != NULL;
}

std::list<sf::Shape*> Univairse::getDrawableObject() const {
  std::list<sf::Shape*> drawableObject;

  for (auto elemPlannet : _planets) {
    drawableObject.push_front(elemPlannet);
  }
  for (auto elemPlayer : _players) {
    drawableObject.push_front(elemPlayer);
  }
  if (_vFinder) {
    drawableObject.push_front(_vFinder);
  }
  if (_arrow) {
    drawableObject.push_front(_arrow);
  }
  return drawableObject;
}

void Univairse::initPlanets() {
  Planet *tmpPlanet = new Planet(500, 500, 100);
  initPlayers(*tmpPlanet);
  _planets.push_front(tmpPlanet);
  _planets.push_front(new Planet(900, 400, 50));
  _planets.push_front(new Planet(1250, 650, 180));
  _planets.push_front(new Planet(1300, 180, 70));
  _planets.push_front(new Planet(250, 180, 40));
}

void Univairse::initPlayers(Planet &planet) {
    Player *player = new Player(planet);
    _players.push_back(player);
}


void Univairse::deleteViewFinder() {
  delete _vFinder;
  _vFinder = NULL;
}

void Univairse::deleteArrow() {
  delete _arrow;
  _arrow = NULL;
}

sf::Vector2f  Univairse::calculateGravity(sf::Vector2f pos) const {
  sf::Vector2f  tra;
  for (auto planet : _planets) {
    tra += planet->getAtraction(pos);
  }
  return tra;
}

bool  Univairse::checkCollision() const {
  for (auto planet : _planets) {
    if (planet->isCollision(_arrow)) {
      return true;
    }
  }
  return false;
}
