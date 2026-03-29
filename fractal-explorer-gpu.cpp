// current max. precision = 15 zoom iterations (2^15 magnification)

#include <cstdio>
#include <SFML/Graphics.hpp>

const int SCREEN_WIDTH = 800;
const int ZOOM_FACTOR = 2;

int main()
{
    float zoom = 1;
    float zoomX = 0;
    float zoomY = 0;
    int zoom_iter = 0;

    sf::RenderWindow window (sf::VideoMode(SCREEN_WIDTH, SCREEN_WIDTH), "Fractal Explorer");
    sf::RectangleShape square (sf::Vector2f((float)SCREEN_WIDTH, (float)SCREEN_WIDTH));

    if (!sf::Shader::isAvailable())
    {
        printf("ERROR: shaders not supported");
        return 1;
    }

    sf::Shader shader;

    if (!shader.loadFromFile("shader.frag", sf::Shader::Fragment))
    {
        printf("ERROR: shader file not found");
        return 1;
    }

    while (window.isOpen())
    {
        sf::Event event;

        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed || event.type == sf::Event::KeyPressed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed)
            {
                shader.setUniform("SCREEN_WIDTH", (float)SCREEN_WIDTH);
                shader.setUniform("zoom", zoom);
                shader.setUniform("zoomX", zoomX);
                shader.setUniform("zoomY", zoomY);

                window.clear();
                window.draw(square, &shader);
                window.display();

                printf("zoom magnitude: %i^%i\n", ZOOM_FACTOR, zoom_iter);
                printf("coordinates: (%f, %f)\n\n", zoomX, zoomY);

                zoom = zoom / ZOOM_FACTOR;
                zoom_iter++;

                sf::Vector2i localPosition = sf::Mouse::getPosition(window);

                zoomX = zoom * ((float)localPosition.x / (float)SCREEN_WIDTH * 4.0 - 2.0) + zoomX;
                zoomY = zoom * ((float)localPosition.y / (float)SCREEN_WIDTH * 4.0 - 2.0) + zoomY;
            }
        }
    }

    return 0;
}
