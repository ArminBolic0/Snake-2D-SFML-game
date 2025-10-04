#include "Food.h"

Food::Food(const std::vector<sf::Vector2f>& positions, const FoodType& type)
{
	if (type == NORMAL)
	{
		body.setRadius(20.f);
		body.setFillColor(sf::Color::Green);
		pointsWorth = 100;
	}
	else if (type == RED)
	{
		body.setRadius(20.f);
		body.setFillColor(sf::Color::Red);
		body.setOutlineThickness(3);
		body.setOutlineColor(sf::Color::Yellow);
		pointsWorth = 200;
	}
	else if(type == SPECIAL)
	{
		body.setRadius(30.f);
		body.setFillColor(sf::Color::Magenta);
		pointsWorth = 500;
	}
	body.setPosition(spawnFood(positions));
}

sf::Vector2f Food::spawnFood(const std::vector<sf::Vector2f>& positions)
{
	int generatedX, generatedY;
	constexpr int GRID_SIZE = 60;
	constexpr int OFFSET = 3;
	bool availableSpawn = false;
	do
	{
		generatedX = rand() % 660 + 1;
		generatedX = generatedX - generatedX % GRID_SIZE + OFFSET;
		generatedY = rand() % 660 + 1;
		generatedY = generatedY - generatedY % GRID_SIZE + OFFSET;
		availableSpawn = true;
		for (auto& position : positions)
		{
			if (position.x == generatedX && position.y == generatedY)
			{
				availableSpawn = false;
				break;
			};
		}
	} while (!availableSpawn);
	sf::Vector2f generatedPosition({static_cast<float>(generatedX), static_cast<float>(generatedY) });
	return generatedPosition;
}

void Food::drawFood(sf::RenderWindow& window)
{
	window.draw(body);
}

const sf::CircleShape& Food::getBody() const
{
	return body;
}

const int Food::getPoints() const
{
	return pointsWorth;
}