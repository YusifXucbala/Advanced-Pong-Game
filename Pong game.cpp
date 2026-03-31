#include "SFML/Graphics.hpp"
#include "SFML/Audio.hpp"
#include <iostream>
#include <algorithm>
#include <cmath>
#include <string>
#include <random>

int magics();

class Mouse { // Mouse input
    public:
        bool is_pressed = false;
        bool on_press = false;
        bool on_release = false;
        bool on_right = false;

        void update() {
            on_press = false;
            on_release = false;
            on_right = false;

            if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
                if (not is_pressed) {
                    on_press = true;
                }

                is_pressed = true;
            }
            else if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right)) {
                if (not is_pressed) {
                    on_press = true;
                    on_right = true;
                }

                is_pressed = true;
            }
            else {
                if (is_pressed) {
                    on_release = true;
                }

                is_pressed = false;
            }
        }
}; // Mouse input // Mouse input

int main() {

    Mouse ms;

    std::string text1 = "0";
    std::string text2 = "0";

    int score1 = 0;
    int score2 = 0;

    bool player2 = false;
    bool win = false;
    bool start = false;
    bool m_working = false;

    float df = 0;
    float aim = 0;

    sf::ContextSettings settings;
    settings.antiAliasingLevel = 4;

    sf::RenderWindow window(sf::VideoMode({ 900, 600 }), "Pong-Game", sf::State::Windowed, settings);

    sf::Clock clock;

    // scores
    sf::Font font("C:/Windows/Fonts/arial.ttf");

    sf::Text scoretext1(font);
    sf::Text scoretext2(font);
    sf::Text winnerleft(font, "  Player 1 won!\nCongralutaions!");
    sf::Text winnerright(font, "  Player 2 won!.\nCongralutaions!");
    sf::Text winner1(font, "      You won!\nCongralutaions!");
    sf::Text winnerai(font, "Computer won!\n     You lost!");
    sf::Text welcome(font, "Welcome to the advanced Pong - Game!\n\n    Please choose the game mode.");
    sf::Text vscomputer(font, "VS Computer");
    sf::Text players2(font, "2 Players");

    // scores
    scoretext1.setString(text1);
    scoretext2.setString(text2);
    scoretext1.setCharacterSize(50);
    scoretext2.setCharacterSize(50);
    scoretext1.setOutlineThickness(10.f);
    scoretext2.setOutlineThickness(10.f);
    scoretext1.setOutlineColor(sf::Color::Black);
    scoretext2.setOutlineColor(sf::Color::Black);
    scoretext1.setPosition({200.f, 280.f});
    scoretext2.setPosition({ 650.f, 280.f });

    // winner's texts
    winnerleft.setOutlineThickness(20.f);
    winnerright.setOutlineThickness(30.f);
    winner1.setOutlineThickness(30.f);
    winnerai.setOutlineThickness(30.f);
    winnerleft.setOutlineColor(sf::Color::Black);
    winnerright.setOutlineColor(sf::Color::Black);
    winner1.setOutlineColor(sf::Color::Black);
    winnerai.setOutlineColor(sf::Color::Black);
    winnerleft.setFillColor(sf::Color::Cyan);
    winnerright.setFillColor(sf::Color::Cyan);
    winner1.setFillColor(sf::Color::Cyan);
    winnerai.setFillColor(sf::Color::Red);

    winnerleft.setCharacterSize(120);
    winnerleft.setPosition({ 30.f, 200.f });

    winnerright.setCharacterSize(120);
    winnerright.setPosition({ 30.f, 180.f });

    winner1.setCharacterSize(120);
    winner1.setPosition({ 40.f, 180.f });

    winnerai.setCharacterSize(120);
    winnerai.setPosition({ 60.f, 180.f });

    // Welcome text
    welcome.setOutlineThickness(7.5f);
    welcome.setOutlineColor(sf::Color::Black);
    welcome.setFillColor(sf::Color::Yellow);
    welcome.setCharacterSize(50);
    welcome.setPosition({ 0.f, 30.f });

    // Button texts
    vscomputer.setOutlineThickness(2.f);
    vscomputer.setOutlineColor(sf::Color::Black);
    vscomputer.setCharacterSize(40.f);
    vscomputer.setPosition({ 110.f, 410.f });
    players2.setOutlineThickness(2.f);
    players2.setOutlineColor(sf::Color::Black);
    players2.setCharacterSize(40.f);
    players2.setPosition({ 590.f, 410.f });

    // Start menu buttons
    sf::RectangleShape button1({ 300.f, 75.f });
    sf::RectangleShape button2({ 300.f, 75.f });
    button1.setPosition({75.f, 400.f});
    button2.setPosition({ 525.f, 400.f });
    button1.setOutlineThickness(10.f);
    button2.setOutlineThickness(10.f);
    button1.setOutlineColor(sf::Color::Black);
    button2.setOutlineColor(sf::Color::Black);
    button1.setFillColor(sf::Color::Blue);
    button2.setFillColor(sf::Color::Blue);

    // Left racket  
    float size_x = 30.f;
    float size_y = 100.f;
    float velo = 0.f;
    float velo2 = 0.f;
    sf::RectangleShape sq({ size_x, size_y });
    sq.setOutlineThickness(5.f);
    sq.setOutlineColor(sf::Color::Black);
    sq.setPosition({ 0.f, 400.f });

    // Right racket
    sf::RectangleShape sq2({ size_x, size_y });
    sq2.setOutlineThickness(5.f);
    sq2.setOutlineColor(sf::Color::Black);
    sq2.setPosition({ 870.f, 400.f });

    // Ball
    float size = 20.f;
    float velocity_x = -0.45f;
    float velocity_y = 0.f;
    sf::CircleShape ball({ size });
    ball.setFillColor(sf::Color::Cyan);
    ball.setPosition({ 450.f, 450.f });

    // Center line and circle
    sf::RectangleShape line({ 20.f, 600.f });
    sf::CircleShape cir({ 60.f });
    sf::CircleShape point({ 10.f });

    line.setOutlineThickness({ 5.f });
    line.setOutlineColor(sf::Color::Black);
    line.setOrigin({ 10.f, 300.f });
    line.setPosition({ 450.f, 300.f });

    cir.setOutlineThickness({ 5.f });
    cir.setOutlineColor(sf::Color::Black);
    cir.setOrigin({ 60.f, 60.f });
    cir.setPosition({ 450.f, 300.f });

    point.setFillColor(sf::Color::Black);
    point.setOrigin({ 10.f, 10.f });
    point.setPosition({ 450.f, 300.f });

    // Magics shapes
    sf::RectangleShape fire({ 20.f, 20.f });
    sf::RectangleShape freeze({ 20.f, 20.f });
    sf::CircleShape block({ 10.f });
    sf::RectangleShape lnm({ 3.f, 600.f });
    fire.setFillColor(sf::Color::Red);
    freeze.setFillColor(sf::Color::Cyan);
    block.setFillColor(sf::Color(127, 127, 127));
    lnm.setFillColor(sf::Color(127, 127, 127));
    lnm.setPosition({ 30.f, 0.f });



    while (window.isOpen()) {

        while (std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            else if (const auto* resized = event->getIf<sf::Event::Resized>()) {
                sf::FloatRect visibleArea({ 0.f, 0.f }, { (float)resized->size.x, (float)resized->size.y });
                window.setView(sf::View(visibleArea));
            }
        }

        sf::Time dt = clock.restart();
        float deltaTime = dt.asSeconds();

        float mouse_x = sf::Mouse::getPosition(window).x;
        float mouse_y = sf::Mouse::getPosition(window).y;
        auto mouse_position = sf::Vector2f(sf::Mouse::getPosition(window));
        sf::Vector2i ps = sf::Mouse::getPosition(window);

        ms.update();

        float window_x = static_cast<float>(window.getSize().x);
        float window_y = static_cast<float>(window.getSize().y);

        // Randomness
        std::random_device rdn;

        std::mt19937 gen(rdn());

        std::uniform_int_distribution<> distribn(35.f, 880.f);
        std::uniform_int_distribution<> distribn2(0.f, 580.f);

        float random_x = distribn(gen);
        float random_y = distribn2(gen);

        
        

        // Start menu
        if (not start) {
            if (button1.getGlobalBounds().contains(mouse_position)) {
                button1.setFillColor(sf::Color::White);
                vscomputer.setFillColor(sf::Color::Blue);

                if (ms.on_press) {
                    button1.setFillColor(sf::Color::Yellow);
                    vscomputer.setFillColor(sf::Color::White);

                    start = true;
                }
            }
            else {
                button1.setFillColor(sf::Color::Blue);
                vscomputer.setFillColor(sf::Color::White);
            }

            if (button2.getGlobalBounds().contains(mouse_position)) {
                button2.setFillColor(sf::Color::White);
                players2.setFillColor(sf::Color::Blue);

                if (ms.on_press) {
                    button2.setFillColor(sf::Color::Yellow);
                    players2.setFillColor(sf::Color::White);

                    start = true;
                    player2 = true;
                }
            }
            else {
                button2.setFillColor(sf::Color::Blue);
                players2.setFillColor(sf::Color::White);
            }
        }
        
        // 1. Left racket moving
        velo = 0.f; // Fix: Reset velocity to 0 when no keys are pressed

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) and (sq.getPosition().y + size_y) < window_y and not win) {
            velo = 0.65f;
            sq.move({ 0.f, velo });
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) and sq.getPosition().y > 0 and not win) {
            velo = -0.65f;
            sq.move({ 0.f, velo });
        }

        //  Racket and Ball Collision
        // Check if moving left, crosses the racket's face, AND is within the racket's top/bottom edges
        if (velocity_x < 0.f and
            ball.getPosition().x <= sq.getPosition().x + size_x and
            ball.getPosition().y + (size * 2.f) >= sq.getPosition().y and
            ball.getPosition().y <= sq.getPosition().y + size_y and not win) {

            velocity_x = -velocity_x;
            velocity_y = velocity_y + velo*0.5f;
        }

        //  Wall collisions
        // Note: SFML CircleShape takes a radius. So the full width/height is size * 2.f!
        if (ball.getPosition().y <= 0.f or (ball.getPosition().y + (size * 2.f)) >= window_y and not win) {
            velocity_y = -velocity_y;
        }
        if (ball.getPosition().x <= 0.f and not win) {
            score2++;

            ball.setPosition({ 450.f, 300.f });

            velocity_y = 0;
        }
        if ((ball.getPosition().x + (size * 2.f)) >= window_x and not win) {
            score1++;

            ball.setPosition({ 450.f, 300.f });

            velocity_y = 0;
        }

        // 2. Right racket moving
        velo2 = 0.f; // Fix: Reset velocity to 0 when no keys are pressed

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) and (sq2.getPosition().y + size_y) < window_y and player2 and not win) {
            velo2 = 0.65f;
            sq2.move({ 0.f, velo2 });
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) and sq2.getPosition().y > 0 and not win) {
            velo2 = -0.65f;
            sq2.move({ 0.f, velo2 });
        }

        // AI racket
        if (not player2 and velocity_x > 0.f and not win) {
            df = (window.getSize().x - ball.getPosition().y - size) / velocity_x;

            aim = velocity_y * df;

            if (sq2.getPosition().y >= 0.f and sq2.getPosition().y + size_y/2 > ball.getPosition().y + size) {
                
                sq2.move({ 0.f, -0.5f });
                
            }
            else if ((sq2.getPosition().y + size_y) <= window_y and sq2.getPosition().y + size_y/2 < ball.getPosition().y + size) {
                sq2.move({ 0.f, 0.5f });
            }
            
            
        }

        // Racket 2 Collision (Right Side)
        if (velocity_x > 0.f and
            ball.getPosition().x + (size * 2.f) >= sq2.getPosition().x and // Changed <= to >=
            ball.getPosition().x <= sq2.getPosition().x + size_x and      // Added to make it precise
            ball.getPosition().y + (size * 2.f) >= sq2.getPosition().y and
            ball.getPosition().y <= sq2.getPosition().y + size_y and not win) {

            velocity_x = -velocity_x;
            velocity_y = velocity_y + velo2 * 0.5f;
        }

        if (score1 >= 10 or score2 >= 10) {
            win = true;
            velocity_x = 0.f;
            velocity_y = 0.f;
        }

        // Magics appering
        /*if (start) {
            switch (magics()) {
            case 1:
                if (not m_working) {
                    fire.setPosition({ random_x, random_y });
                }

                m_working = true;
            }
        }*/
        

        ball.move({ velocity_x, velocity_y });

        text1 = std::to_string(score1);
        text2 = std::to_string(score2);

        scoretext1.setString(text1);
        scoretext2.setString(text2);
        

        window.clear(sf::Color::Green);

        if (start) {
            window.draw(line);
            window.draw(cir);
            window.draw(point);
            window.draw(scoretext1);
            window.draw(scoretext2);


            window.draw(sq);
            window.draw(sq2);
            window.draw(ball);

            if (m_working) {
                window.draw(fire);
            }
        }
        else {
            window.draw(welcome);
            window.draw(button1);
            window.draw(button2);
            window.draw(vscomputer);
            window.draw(players2);
        }

        if (win) {
            if (player2) {
                if (score1 >= 10) {
                    window.draw(winnerleft);
                }
                else {
                    window.draw(winnerright);
                }
                
            }
            else {
                if (score1 >= 10) {
                    window.draw(winner1);
                }
                else {
                    window.draw(winnerai);
                }
            }
        }

        window.display();
    }

    return 0;
}

int magics() {
    std::random_device rd;

    std::mt19937 gen(rd());

    std::uniform_int_distribution<> distrib(1, 100);

    int random_number1 = distrib(gen);

    if ((random_number1 % 20) == 1) {
        return 1;
    }
    else if ((random_number1 % 20) == 2) {
        return 2;
    }
    else if ((random_number1 % 20) == 3) {
        return 3;
    }

    return 0;
}