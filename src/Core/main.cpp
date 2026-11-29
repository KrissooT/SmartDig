#include "Application.h"

int main()
{
    Application app;
    sf::Clock clock;

    while (app.IsRunning()) {

        app.ProcessEvents();

        const float dt = clock.restart().asSeconds();

        app.Update(dt);
        app.Render();
    }

    return 0;
}