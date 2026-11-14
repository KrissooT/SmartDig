#include "Excavator.h"
#include <iostream>
#include <SFML/Graphics.hpp>

int main()
{
    //sf::RenderWindow window(sf::VideoMode({ 200, 200 }), "SFML works!");
    //sf::CircleShape shape(100.f);
    //shape.setFillColor(sf::Color::Green);

    //while (window.isOpen())
    //{
    //    while (const std::optional event = window.pollEvent())
    //    {
    //        if (event->is<sf::Event::Closed>())
    //            window.close();
    //    }

    //    window.clear();
    //    window.draw(shape);
    //    window.display();
    //}

    const ExcavatorGeometry geometry{
        2085.0f,
        1100.0f,
        885.0f,
        875.0f
    };

    Excavator excavator(geometry);

    const ExcavatorAngles angles{
    0.523599f,
    -0.349066f,
    -0.174533f
    };

    const Point2D bucketTip = excavator.calculateBucketTip(angles);

    std::cout << "Bucket tip X: " << bucketTip.x << " mm\n";
    std::cout << "Bucket tip Y: " << bucketTip.y << " mm\n";

    return 0;

}