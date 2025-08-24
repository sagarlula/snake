#include <common.hpp>

int N = 30, M = 20;
float size = 16.0f;
unsigned int w = size * N;
unsigned int h = size * M;

int dir, num = 4;

struct Snake
{
        float x, y;
} s[100];

struct Fruit
{
        float x, y;
} f;

void Tick()
{
        for (int i = num; i > 0; --i)
        {
                s[i].x = s[i - 1].x;
                s[i].y = s[i - 1].y;
        }

        if (dir == 0)
                s[0].y += 1;
        if (dir == 1)
                s[0].x -= 1;
        if (dir == 2)
                s[0].x += 1;
        if (dir == 3)
                s[0].y -= 1;

        if ((s[0].x == f.x) && (s[0].y == f.y))
        {
                num++;
                f.x = rand() % N;
                f.y = rand() % M;
        }

        if (s[0].x > N)
                s[0].x = 0;
        if (s[0].x < 0)
                s[0].x = N;
        if (s[0].y > M)
                s[0].y = 0;
        if (s[0].y < 0)
                s[0].y = M;

        for (int i = 1; i < num; i++)
                if (s[0].x == s[i].x && s[0].y == s[i].y)
                        num = i;
}

int main()
{
        srand(time(0));

        sf::RenderWindow window(sf::VideoMode({w, h}), "Snake");

        sf::Texture t1, t2;
        std::string assets = ASSETS_PATH;
        [[maybe_unused]] bool okt1 = t1.loadFromFile(assets + "/images/white.png");
        [[maybe_unused]] bool okt2 = t2.loadFromFile(assets + "/images/red.png");

        sf::Sprite sprite1(t1);
        sf::Sprite sprite2(t2);

        sf::Clock clock;
        float timer = 0, delay = 0.1;

        f.x = 10;
        f.y = 10;

        while (window.isOpen())
        {
                float time = clock.getElapsedTime().asSeconds();
                clock.restart();
                timer += time;

                while (const std::optional<sf::Event> event = window.pollEvent())
                {
                        if (event->is<sf::Event::Closed>())
                                window.close();
                        if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>())
                        {
                                if (keyPressed->scancode == sf::Keyboard::Scancode::Right)
                                {
                                        dir = 2;
                                }
                                if (keyPressed->scancode == sf::Keyboard::Scancode::Left)
                                {
                                        dir = 1;
                                }
                                if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
                                {
                                        dir = 3;
                                }
                                if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
                                {
                                        dir = 0;
                                }
                        }
                }
                if (timer > delay)
                {
                        timer = 0;
                        Tick();
                }

                ////// draw  ///////
                window.clear();

                for (int i = 0; i < N; i++)
                        for (int j = 0; j < M; j++)
                        {
                                sprite1.setPosition({i * size, j * size});
                                window.draw(sprite1);
                        }

                for (int i = 0; i < num; i++)
                {
                        sprite2.setPosition({s[i].x * size, s[i].y * size});
                        window.draw(sprite2);
                }

                sprite2.setPosition({f.x * size, f.y * size});
                window.draw(sprite2);

                window.display();
        }

        return 0;
}
