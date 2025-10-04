#pragma once

#include "SFML/Graphics.hpp"

enum FoodType { NORMAL, RED, SPECIAL };

class Food
{
	sf::CircleShape body;
	bool eaten{ false };
	int pointsWorth;
public:

	Food(const std::vector<sf::Vector2f>& positions, const FoodType& type);
	sf::Vector2f spawnFood(const std::vector<sf::Vector2f>& positions);
	void drawFood(sf::RenderWindow& window);
	const sf::CircleShape& getBody() const;
	const int getPoints() const;
};