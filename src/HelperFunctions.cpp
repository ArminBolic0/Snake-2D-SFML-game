#include "HelperFunctions.h"



[[nodiscard]] sf::Font loadFont()
{
	sf::Font temp;
	temp.openFromFile("C:/Windows/Fonts/arial.ttf");
	return temp;
}

