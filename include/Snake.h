#pragma once

#include "SFML/Graphics.hpp"

#include "Food.h"

enum Direction { RIGHT, LEFT, UP, DOWN };

class Snake
{
	struct Node
	{
		sf::RectangleShape body;
		Node* next;
		Direction dir;
		sf::Vector2f previousPosition;
		
		Node() : body({100, 100}), dir(RIGHT)
		{}
	};
	Direction dir;
	Node* head;
	
	void addNodeP(Node* currentNode);
	void drawSnakeP(sf::RenderWindow& window, Node* currentNode);
	int countNodesP(Node* currentNode, int counter);
public:
	Snake();
	void movement();
	void changeDirection(Direction newDirection);
	void addNode();
	void drawSnake(sf::RenderWindow& window);
	int countNodes();
	[[nodiscard]]bool suicideCollision();
	void getPositions(std::vector<sf::Vector2f>& positions);
	bool checkFoodCollision(std::vector<Food>& foodObjects, int& points);
};