#include "SFML/Graphics.hpp"

#include <string>

#include "HelperFunctions.h"
#include "Snake.h"
#include "Food.h"


int main()
{
    srand(time(NULL));
    sf::RenderWindow window(sf::VideoMode({ 800, 800 }), "Snake");
    sf::Font font;
    font = loadFont();
    sf::Color backgroundColor = sf::Color::White;
    bool xMove = true;
    Snake newSnake{};

    sf::Clock moveClock;
    sf::Time moveDelay = sf::seconds(0.3);
    sf::Time moveElapsed = sf::Time::Zero;

    // this chunk of code prevents players from bugging game by clicking two movement buttons fast
    sf::Clock inputClock;
    sf::Time inputDelay = sf::seconds(0.4);
    sf::Time inputElapsed = sf::Time::Zero;
    bool input = true;

    sf::Clock foodSpawnClock;
    sf::Time foodSpawnDelay = sf::seconds(5);
    sf::Time foodSpawnElapsed = sf::Time::Zero;
    int foodTypeRandomizer;

    sf::Time delayChange = sf::seconds(0.01); // used to speed up game everytime player picks up food

    bool alive = true;

    int points = 0;

    sf::Text score(font, "0", 50);
    score.setFillColor(sf::Color::White);
    score.setPosition({ 20, 720 });
    std::string scoreText = "Score: 0";

    sf::RectangleShape scoreTab({ 800, 100 });
    scoreTab.setFillColor(sf::Color::Red);
    scoreTab.setPosition({ 0, 700 });

    std::vector<sf::Vector2f> takenPositions;
    std::vector<Food> foodObjects;

    while (window.isOpen())
    {

        while (const std::optional event = window.pollEvent())
        {
            if (event->is < sf::Event::Closed>())
            {
                window.close();
            }
                if (auto key = event->getIf<sf::Event::KeyPressed>())
                {
                    if (key->code == sf::Keyboard::Key::Space)
                    {
                        newSnake.addNode();
                    }
                    else if (key->code == sf::Keyboard::Key::Left)
                    {
                        newSnake.changeDirection(LEFT);
                    }
                    else if (key->code == sf::Keyboard::Key::Right)
                    {
                        newSnake.changeDirection(RIGHT);
                    }
                    else if (key->code == sf::Keyboard::Key::Up)
                    {
                        newSnake.changeDirection(UP);
                    }
                    else if (key->code == sf::Keyboard::Key::Down)
                    {
                        newSnake.changeDirection(DOWN);
                    }
                }
      

        }
        if (alive)
        {
            takenPositions.clear();
            newSnake.getPositions(takenPositions);

            inputElapsed += inputClock.restart();
            if (inputElapsed >= inputDelay)
            {
                input = true;
                inputElapsed -= inputDelay;
            }

            foodSpawnElapsed += foodSpawnClock.restart();
            if (foodSpawnElapsed >= foodSpawnDelay)
            {
                foodTypeRandomizer = rand() % 20 + 1;
                if (foodTypeRandomizer >= 1 && foodTypeRandomizer <= 10)
                {
                    score.setString(scoreText);
                    Food newFood(takenPositions, NORMAL);
                    foodObjects.push_back(newFood);
                    foodSpawnElapsed -= foodSpawnDelay;
                }
                else if (foodTypeRandomizer >= 11 && foodTypeRandomizer <= 17)
                {
                    score.setString(scoreText);
                    Food newFood(takenPositions, RED);
                    foodObjects.push_back(newFood);
                    foodSpawnElapsed -= foodSpawnDelay;
                }
                if (foodTypeRandomizer >= 18 && foodTypeRandomizer <= 20)
                {
                    score.setString(scoreText);
                    Food newFood(takenPositions, SPECIAL);
                    foodObjects.push_back(newFood);
                    foodSpawnElapsed -= foodSpawnDelay;
                }
            }

            moveElapsed += moveClock.restart();
            if (moveElapsed >= moveDelay)
            {
                moveElapsed -= moveDelay;
                newSnake.movement();
            }

            alive = newSnake.suicideCollision();
            newSnake.suicideCollision();
            if (newSnake.checkFoodCollision(foodObjects, points))
            {
                moveDelay -= delayChange;
                inputDelay -= delayChange;
                foodSpawnDelay -= delayChange;
                
            };
            scoreText = "SCORE: " + std::to_string(points);
            score.setString(scoreText);
        }

        window.clear(backgroundColor);
        newSnake.drawSnake(window);
        window.draw(scoreTab);
        window.draw(score);
        for (auto& food : foodObjects)
        {
            food.drawFood(window);
        }
        window.display();
    }
    return 0;
}



