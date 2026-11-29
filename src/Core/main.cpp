#include "Excavator.h"
#include "ExcavatorRenderer.h"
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

    excavator.setAngles(angles);

    const ExcavatorPoints points = excavator.calculatePoints(excavator.getAngles());

    ExcavatorRenderer renderer(excavator);

    sf::RenderWindow window(sf::VideoMode({ 1280, 720 }), "SmartDig");

    renderer.updateGroundLine(window.getSize());

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* resized = event->getIf<sf::Event::Resized>()) {
                renderer.updateGroundLine(resized->size);
            }

        }

        window.clear();
        renderer.draw(window);
        window.display();
    }

    std::cout << "Bucket tip X: " << points.bucketTip.x << " mm\n";
    std::cout << "Bucket tip Y: " << points.bucketTip.y << " mm\n";

    return 0;



}