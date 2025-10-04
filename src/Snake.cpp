#include "Snake.h"


Snake::Snake(): dir(RIGHT)
{
	head = new Node();
	head->body.setSize({ 50, 50 });
	head->body.setFillColor(sf::Color::Red);
	head->body.setPosition({ 300, 300 });
	head->body.setOutlineColor(sf::Color::Black);
	head->body.setOutlineThickness(5);
	head->next = nullptr;
}

void Snake::addNodeP(Node* currentNode)
{
	if (currentNode->next != nullptr)
		return addNodeP(currentNode->next);
	Node* newNode = new Node();
	newNode->body.setFillColor(sf::Color::Red);
	newNode->body.setSize({ 50, 50 });
	newNode->body.setPosition(currentNode->previousPosition);
	newNode->body.setOutlineColor(sf::Color::Black);
	newNode->body.setOutlineThickness(5);
	newNode->next = nullptr;
	currentNode->next = newNode;
}

void Snake::addNode()
{
	addNodeP(head);
}

void Snake::drawSnakeP(sf::RenderWindow& window, Node* currentNode)
{
	if (currentNode == nullptr) return;
	window.draw(currentNode->body);
	return drawSnakeP(window, currentNode->next);
}

void Snake::drawSnake(sf::RenderWindow& window)
{
	drawSnakeP(window, head);
}

void Snake::changeDirection(Direction newDirection)
{
	if (dir == DOWN && newDirection != UP) dir = newDirection;
	if (dir == UP && newDirection != DOWN) dir = newDirection;
	if (dir == RIGHT && newDirection != LEFT) dir = newDirection;
	if (dir == LEFT && newDirection != RIGHT) dir = newDirection;
}

void Snake::movement()
{
	Node* currentNode = head;	
	currentNode->previousPosition = currentNode->body.getPosition();
	if (dir == RIGHT)
	{
		if (head->body.getPosition().x > 820) head->body.setPosition({ 0, head->body.getPosition().y });
		else head->body.move({ 60, 0 });
	}
	else if (dir == LEFT)
	{
		if (head->body.getPosition().x < -20) head->body.setPosition({ 780, head->body.getPosition().y });
		else head->body.move({ -60, 0 });
	}
	else if (dir == UP)
	{
		if (head->body.getPosition().y < -20)  head->body.setPosition({ head->body.getPosition().x, 660 });
		else head->body.move({ 0, -60 });
	}
	else if (dir == DOWN)
	{
		if (head->body.getPosition().y > 710) head->body.setPosition({ head->body.getPosition().x, 0 });
		else head->body.move({ 0, 60 });
	}
	while (currentNode->next)
	{
		if (currentNode->next->body.getPosition().x < currentNode->previousPosition.x) currentNode->next->dir = RIGHT;
		else if (currentNode->next->body.getPosition().x > currentNode->previousPosition.x) currentNode->next->dir = LEFT;
		else if (currentNode->next->body.getPosition().y < currentNode->previousPosition.y) currentNode->next->dir = DOWN;
		else if (currentNode->next->body.getPosition().y > currentNode->previousPosition.y) currentNode->next->dir = UP;
		
		currentNode->next->previousPosition = currentNode->next->body.getPosition();
		currentNode->next->body.setPosition(currentNode->previousPosition);
		currentNode = currentNode->next;
	}

}

int Snake::countNodesP(Node* currentNode, int counter)
{
	while (currentNode->next)
	{
		counter++;
		currentNode = currentNode->next;
	}
	return counter;
}

int Snake::countNodes()
{
	return countNodesP(head, 1);
}

[[nodiscard]] bool Snake::suicideCollision()
{
	Node* currentNode = head->next;
	while (currentNode)
	{
		if (currentNode->body.getGlobalBounds().findIntersection(head->body.getGlobalBounds()))
		{
			currentNode->body.setFillColor(sf::Color::Black);
			return false;
		};
		currentNode = currentNode->next;
	}
	return true;
}

void Snake::getPositions(std::vector<sf::Vector2f>& positions)
{
	Node* currentNode = head;
	while (currentNode)
	{
		positions.push_back(currentNode->body.getPosition());
		currentNode = currentNode->next;
	}
}

bool Snake::checkFoodCollision(std::vector<Food>& foodObjects, int& points)
{
	int vectorIndex = 0;
	for (auto& food : foodObjects)
	{
		if (head->body.getGlobalBounds().contains(food.getBody().getPosition()))
		{
			points += foodObjects[vectorIndex].getPoints();
			foodObjects.erase(foodObjects.begin() + vectorIndex);
			addNode();
			return true;
		};
		vectorIndex++;
	}
	return false;
}