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
    bool fire_running = false;
    bool freeze_running = false;
    bool block_running = false;
    bool betweentime = true;
    bool firecontinuingtime = false;
    bool blockcontinuing1time = false;
    bool freezecontinuing1time = false;
    bool blockcontinuing2time = false;
    bool freezecontinuing2time = false;
    bool finishing = false;

    float df = 0;
    float aim = 0;

    sf::ContextSettings settings;
    settings.antiAliasingLevel = 4;

    sf::RenderWindow window(sf::VideoMode({ 900, 600 }), "Pong-Game", sf::State::Windowed, settings);

    sf::Clock clock;
    sf::Clock magicTimer;
    sf::Clock contionustimer;
    sf::Clock contionusmagictimer;

    // Win and score texts
    sf::Font font("C:/Windows/Fonts/arial.ttf");

    sf::Text scoretext1(font);
    sf::Text scoretext2(font);
    sf::Text winnerleft(font, "  Player 1 won!\nCongralutaions!\nDo you want to play again?");
    sf::Text winnerright(font, "  Player 2 won!.\nCongralutaions!\nDo you want to play again?");
    sf::Text winner1(font, "      You won!\nCongralutaions!\nDo you want to play again?");
    sf::Text winnerai(font, "Computer won!\n     You lost!\nDo you want to play again?");
    sf::Text welcome(font, "Welcome to The Advanced Pong - Game!\n\n    Please choose the game mode.");
    sf::Text vscomputer(font, "VS Computer\n(Derios)");
    sf::Text players2(font, "2 Players");
    sf::Text notaccepting(font, "No, thanks.");
    sf::Text thanking(font, "Thanks for playing!");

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
    winnerleft.setOutlineThickness(10.f);
    winnerright.setOutlineThickness(15.f);
    winner1.setOutlineThickness(15.f);
    winnerai.setOutlineThickness(15.f);
    winnerleft.setOutlineColor(sf::Color::Black);
    winnerright.setOutlineColor(sf::Color::Black);
    winner1.setOutlineColor(sf::Color::Black);
    winnerai.setOutlineColor(sf::Color::Black);
    winnerleft.setFillColor(sf::Color::Cyan);
    winnerright.setFillColor(sf::Color::Cyan);
    winner1.setFillColor(sf::Color::Cyan);
    winnerai.setFillColor(sf::Color::Red);

    winnerleft.setCharacterSize(40);
    winnerleft.setPosition({ 200.f, 100.f });

    winnerright.setCharacterSize(40);
    winnerright.setPosition({ 200.f, 90.f });

    winner1.setCharacterSize(40);
    winner1.setPosition({ 200.f, 90.f });

    winnerai.setCharacterSize(40);
    winnerai.setPosition({ 200.f, 90.f });

    // Welcome and ending text
    welcome.setOutlineThickness(7.5f);
    welcome.setOutlineColor(sf::Color::Black);
    welcome.setFillColor(sf::Color::Yellow);
    welcome.setCharacterSize(50);
    welcome.setPosition({ 0.f, 30.f });

    thanking.setOutlineThickness(7.5f);
    thanking.setOutlineColor(sf::Color::Black);
    thanking.setFillColor(sf::Color::Yellow);
    thanking.setCharacterSize(100);
    thanking.setPosition({ 50.f, 60.f });

    // Button texts
    vscomputer.setOutlineThickness(2.f);
    vscomputer.setOutlineColor(sf::Color::Black);
    vscomputer.setCharacterSize(32.f);
    vscomputer.setPosition({ 110.f, 400.f });
    players2.setOutlineThickness(2.f);
    players2.setOutlineColor(sf::Color::Black);
    players2.setCharacterSize(40.f);
    players2.setPosition({ 590.f, 410.f });
    notaccepting.setOutlineThickness(1.3f);
    notaccepting.setOutlineColor(sf::Color::Black);
    notaccepting.setCharacterSize(26.f);
    notaccepting.setPosition({ 668.f, 407.f });

    // Start menu buttons
    sf::RectangleShape button1({ 300.f, 75.f });
    sf::RectangleShape button2({ 300.f, 75.f });
    sf::RectangleShape button3({ 200.f, 50.f });
    button1.setPosition({75.f, 400.f});
    button2.setPosition({ 525.f, 400.f });
    button3.setPosition({ 625.f, 400.f });
    button1.setOutlineThickness(10.f);
    button2.setOutlineThickness(10.f);
    button3.setOutlineThickness(7.f);
    button1.setOutlineColor(sf::Color::Black);
    button2.setOutlineColor(sf::Color::Black);
    button3.setOutlineColor(sf::Color::Black);
    button1.setFillColor(sf::Color::Blue);
    button2.setFillColor(sf::Color::Blue);
    button3.setFillColor(sf::Color::Blue);

    // Left racket  
    float size_x = 30.f;
    float size_y = 100.f;
    float velo = 0.f;
    float velo2 = 0.f;
    sf::RectangleShape sq({ size_x, size_y });
    sq.setOutlineThickness(5.f);
    sq.setOutlineColor(sf::Color::Black);
    sq.setPosition({ 0.f, 250.f });

    // Right racket
    sf::RectangleShape sq2({ size_x, size_y });
    sq2.setOutlineThickness(5.f);
    sq2.setOutlineColor(sf::Color::Black);
    sq2.setPosition({ 870.f, 250.f });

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
    sf::RectangleShape fire({ 40.f, 40.f });
    sf::RectangleShape freeze({ 40.f, 40.f });
    sf::CircleShape block({ 20.f });
    sf::RectangleShape lnm({ 3.f, 600.f });
    fire.setFillColor(sf::Color(255, 165, 0));
    freeze.setFillColor(sf::Color::Cyan);
    block.setFillColor(sf::Color(127, 127, 127));
    lnm.setFillColor(sf::Color(127, 127, 127));
    fire.setOutlineThickness({ 1.f });
    fire.setOutlineColor(sf::Color::Black);
    freeze.setOutlineThickness({ 1.f });
    freeze.setOutlineColor(sf::Color::Black);
    block.setOutlineThickness({ 1.f });
    block.setOutlineColor(sf::Color::Black);

    // Blocks
    sf::RectangleShape blockwall1({ 10.f, 600.f });
    sf::RectangleShape blockwall2({ 10.f, 600.f });
    blockwall1.setFillColor(sf::Color(127, 127, 127));
    blockwall2.setFillColor(sf::Color(127, 127, 127));
    blockwall1.setPosition({ 0.f, 0.f });
    blockwall2.setPosition({ 890.f, 0.f });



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
        float seconds = clock.getElapsedTime().asSeconds();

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

        std::uniform_int_distribution<> distribn(70.f, 840.f);
        std::uniform_int_distribution<> distribn2(0.f, 580.f);

        float random_x = distribn(gen);
        float random_y = distribn2(gen);

        
        

        // Start menu
        if (not start or win) {
            if (button1.getGlobalBounds().contains(mouse_position)) {
                button1.setFillColor(sf::Color::White);
                vscomputer.setFillColor(sf::Color::Blue);

                if (ms.on_press) {
                    button1.setFillColor(sf::Color::Yellow);
                    vscomputer.setFillColor(sf::Color::White);

                    start = true;
                    win = false;
                    player2 = false;
                    score1 = 0;
                    score2 = 0;

                    velocity_x = -0.45f;
                    velocity_y = 0.f;

                    ball.setPosition({ 450.f, 300.f });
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
                    win = false;
                    player2 = true;
                    finishing = false;

                    score1 = 0;
                    score2 = 0;

                    velocity_x = -0.45f;
                    velocity_y = 0.f;
                }
            }
            else {
                button2.setFillColor(sf::Color::Blue);
                players2.setFillColor(sf::Color::White);
            }

            if (button3.getGlobalBounds().contains(mouse_position) and not button2.getGlobalBounds().contains(mouse_position)) {
                button3.setFillColor(sf::Color::White);
                notaccepting.setFillColor(sf::Color::Blue);

                if (ms.on_press) {
                    button3.setFillColor(sf::Color::Yellow);
                    notaccepting.setFillColor(sf::Color::White);

                    finishing = true;
                    start = false;
                    win = false;
                }
            }
            else {
                button3.setFillColor(sf::Color::Blue);
                notaccepting.setFillColor(sf::Color::White);
            }
        }
        
        // 1. Left racket moving
        velo = 0.f; // Fix: Reset velocity to 0 when no keys are pressed

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) and (sq.getPosition().y + size_y) < window_y and not win and not freezecontinuing1time) {
            velo = 0.65f;
            sq.move({ 0.f, velo });
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) and sq.getPosition().y > 0 and not win and not freezecontinuing1time) {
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

            if (firecontinuingtime) {
                firecontinuingtime = false;

                ball.setFillColor(sf::Color::Cyan);
                velocity_x /= 1.5f;
                velocity_y /= 1.5f;
            }
        }

        //  Wall collisions
        // Note: SFML CircleShape takes a radius. So the full width/height is size * 2.f!
        if (ball.getPosition().y <= 0.f or (ball.getPosition().y + (size * 2.f)) >= window_y and not win) {
            velocity_y = -velocity_y;
        }
        if (ball.getPosition().x <= 0.f and not win) {
            if (blockcontinuing1time) {
                velocity_x = std::abs(velocity_x); // Force move right
            }
            else {
                score2++;
                ball.setPosition({ 450.f, 300.f });
                velocity_y = 0;
            }
            if (firecontinuingtime) {
                firecontinuingtime = false;

                ball.setFillColor(sf::Color::Cyan);
            }
        }

        // Right side collision
        if ((ball.getPosition().x + (size * 2.f)) >= window_x and not win) {
            if (blockcontinuing2time) {
                velocity_x = -std::abs(velocity_x); // Force move left
            }
            else {
                score1++;
                ball.setPosition({ 450.f, 300.f });
                velocity_y = 0;
            }
            if (firecontinuingtime) {
                firecontinuingtime = false;

                ball.setFillColor(sf::Color::Cyan);
            }
        }

        // 2. Right racket moving
        velo2 = 0.f; // Fix: Reset velocity to 0 when no keys are pressed

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) and (sq2.getPosition().y + size_y) < window_y and player2 and not win and not freezecontinuing2time) {
            velo2 = 0.65f;
            sq2.move({ 0.f, velo2 });
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) and sq2.getPosition().y > 0 and not win and not freezecontinuing2time) {
            velo2 = -0.65f;
            sq2.move({ 0.f, velo2 });
        }

        // AI racket
        if (not player2 and velocity_x > 0.f and not win and not freezecontinuing2time) {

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

            if (firecontinuingtime) {
                firecontinuingtime = false;

                ball.setFillColor(sf::Color::Cyan);
                velocity_x /= 1.5f;
                velocity_y /= 1.5f;
            }
        }

        if (score1 >= 10 or score2 >= 10) {
            win = true;
            velocity_x = 0.f;
            velocity_y = 0.f;

            button1.setSize({ 200.f, 50.f });
            button2.setSize({ 200.f, 50.f });
            button1.setPosition({ 75.f, 400.f });
            button2.setPosition({ 350.f, 400.f });
            button1.setOutlineThickness(7.f);
            button2.setOutlineThickness(7.f);

            vscomputer.setCharacterSize(26.f);
            vscomputer.setPosition({ 97.f, 407.f });
            players2.setCharacterSize(26.f);
            players2.setPosition({ 393.f, 407.f });
            vscomputer.setOutlineThickness(1.3f);
            players2.setOutlineThickness(1.3f);
        }

        // Magics appering
        if (not betweentime) {
            contionustimer.restart();

            betweentime = true;
        }

        if (start and contionustimer.getElapsedTime().asSeconds() > 10.f and not blockcontinuing1time and not freezecontinuing2time and not firecontinuingtime and not blockcontinuing2time and not freezecontinuing1time) {
            switch (magics()) {
            case 1:
                if (not m_working) {
                    fire.setPosition({ random_x, random_y });
                    magicTimer.restart(); // Start counting 10 seconds NOW
                    fire_running = true;
                }
                m_working = true;
                break;

            case 2:
                if (not m_working) {
                    block.setPosition({ random_x, random_y });
                    magicTimer.restart(); // Start counting 10 seconds NOW
                    block_running = true;
                }
                m_working = true;
                break;

            case 3:
                if (not m_working) {
                    freeze.setPosition({ random_x, random_y });
                    magicTimer.restart(); // Start counting 10 seconds NOW
                    freeze_running = true;
                }
                m_working = true;
                break; // Added your missing break here!
            }
        }

        // Ending magics' effects
        if (contionusmagictimer.getElapsedTime().asSeconds() > 2.f ) {
            firecontinuingtime = false;    // Effect ends
            freezecontinuing1time = false; // Freeze ends
            freezecontinuing2time = false; // Freeze ends

            ball.setFillColor(sf::Color::Cyan);
            sq.setFillColor(sf::Color::White);
            sq2.setFillColor(sf::Color::White);
        }
        if (contionusmagictimer.getElapsedTime().asSeconds() > 5.f) {
            blockcontinuing1time = false;
            blockcontinuing2time = false;
        }

        // Ball and Magic collision
        if (m_working and not blockcontinuing1time and not freezecontinuing1time and not firecontinuingtime and not blockcontinuing2time and not freezecontinuing2time) {

            // 1. Check FIRE collision
            if (fire_running and ball.getGlobalBounds().findIntersection(fire.getGlobalBounds())) {

                contionusmagictimer.restart();

                ball.setFillColor(sf::Color::Red);

                // --- PUT YOUR FIRE EFFECT HERE ---
                velocity_x *= 1.5f;
                velocity_y *= 1.5f;// Example: Speed up the ball

                // Reset the magic system so it disappears
                m_working = false;
                fire_running = false;
                betweentime = false;
                firecontinuingtime = true;
            }

            

            // 2. Check BLOCK collision
            else if (block_running and ball.getGlobalBounds().findIntersection(block.getGlobalBounds())) {

                contionusmagictimer.restart();

                // Reset the magic system
                m_working = false;
                block_running = false;
                betweentime = false;
                
                if (velocity_x > 0.f) {
                    blockcontinuing1time = true;
                }
                else {
                    blockcontinuing2time = true;
                }
            }

            // 3. Check FREEZE collision
            else if (freeze_running and ball.getGlobalBounds().findIntersection(freeze.getGlobalBounds())) {
                
                contionusmagictimer.restart();

                // Reset the magic system
                m_working = false;
                freeze_running = false;
                betweentime = false;
                
                if (velocity_x > 0.f) {
                    freezecontinuing2time = true;

                    sq2.setFillColor(sf::Color::Cyan);
                }
                else {
                    freezecontinuing1time = true;

                    sq.setFillColor(sf::Color::Cyan);
                }
            }
        }

        
        
        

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

            if (m_working and not win and not finishing) {
                // Check if the timer has NOT passed 10 seconds yet
                if (magicTimer.getElapsedTime().asSeconds() < 10.f) {
                    if (fire_running)   window.draw(fire);
                    if (block_running)  window.draw(block);
                    if (freeze_running) window.draw(freeze);
                }
                else {
                    // Time is up! Reset everything
                    m_working = false;
                    fire_running = false;
                    block_running = false;
                    freeze_running = false;
                    betweentime = false;
                }
                
            }

            if (blockcontinuing1time) {
                window.draw(blockwall1);
            }
            else if (blockcontinuing2time) {
                window.draw(blockwall2);
            }
        }
        else if (not start and not win and not finishing) {
            window.draw(welcome);
            window.draw(button1);
            window.draw(button2);
            window.draw(vscomputer);
            window.draw(players2);
        }

        else if (not start and finishing) {
            window.draw(thanking);
        }

        if (win and not finishing) {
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

            window.draw(button1);
            window.draw(button2);
            window.draw(button3);

            window.draw(vscomputer);
            window.draw(players2);
            window.draw(notaccepting);

            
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

    if ((random_number1 % 50) == 1) {
        return 1;
    }
    else if ((random_number1 % 50) == 2) {
        return 2;
    }
    else if ((random_number1 % 50) == 3) {
        return 3;
    }

    return 0;
}