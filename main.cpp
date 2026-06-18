// library
#include <SFML/Graphics.hpp>
#include <iostream>
#include <windows.h>
#include <xinput.h>

// main program
int main()
{
    // create window
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 4;
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Title", sf::State::Windowed, settings);
    
    // set threshold of joystick axis move event
    window.setJoystickThreshold(0.1f);

    // frame rate limit
    float fps_max = 60.f;
    float dt_min  = 1.f / fps_max;
    sf::Clock clock;

    // window loop
    while (window.isOpen())
    {
        // delta time
        float dt = clock.getElapsedTime().asSeconds();
        if (dt >= dt_min)
        {
            clock.restart();

            // events
            while (auto const event = window.pollEvent())
            {
                // on window close
                if (event->is<sf::Event::Closed>())
                {
                    // close window
                    window.close();
                }

                // on window resize
                else if (auto const* resized = event->getIf<sf::Event::Resized>())
                {
                    // update view
                    window.setView(sf::View(sf::FloatRect({0.f, 0.f}, sf::Vector2f(resized->size))));
                }

                // on joystick connect
                else if (auto const* joystick = event->getIf<sf::Event::JoystickConnected>())
                {
                    std::cout << "joystick " << joystick->joystickId << " is connected\n";
                }

                // on joystick disconnect
                else if (auto const* joystick = event->getIf<sf::Event::JoystickDisconnected>())
                {
                    std::cout << "joystick " << joystick->joystickId << " is disconnected\n";
                }

                // on joystick button press
                else if (auto const* joystick = event->getIf<sf::Event::JoystickButtonPressed>())
                {
                    std::cout << "joystick " << joystick->joystickId;
                    std::cout << ", button " << joystick->button << " is pressed\n";
                }
            
                // on joystick button release
                else if (auto const* joystick = event->getIf<sf::Event::JoystickButtonReleased>())
                {
                    std::cout << "joystick " << joystick->joystickId;
                    std::cout << ", button " << joystick->button << " is released\n";
                }

                // on joystick axis move
                else if (auto const* joystick = event->getIf<sf::Event::JoystickMoved>())
                {
                    std::cout << "joystick " << joystick->joystickId;
                    std::cout << ", axis ";
                    switch (joystick->axis)
                    {
                        case sf::Joystick::Axis::X: std::cout << "X = "; break;
                        case sf::Joystick::Axis::Y: std::cout << "Y = "; break;
                        case sf::Joystick::Axis::Z: std::cout << "Z = "; break;
                        case sf::Joystick::Axis::R: std::cout << "R = "; break;
                        case sf::Joystick::Axis::U: std::cout << "U = "; break;
                        case sf::Joystick::Axis::V: std::cout << "V = "; break;
                        case sf::Joystick::Axis::PovX: std::cout << "PovX = "; break;
                        case sf::Joystick::Axis::PovY: std::cout << "PovY = "; break;
                    }
                    std::cout << joystick->position << '\n';
                }
            }

            // // connection
            // std::cout << sf::Joystick::isConnected(0) << '\n';

            // // name
            // std::cout << sf::Joystick::getIdentification(0).name.toAnsiString() << '\n';

            // buttons
            // for (int i = 0;  i < sf::Joystick::getButtonCount(0);  i++)
            // {
            //     std::cout << sf::Joystick::isButtonPressed(0, i) << ' ';
            // }
            // std::cout << '\n';

            // // left stick
            // float x = sf::Joystick::getAxisPosition(0, sf::Joystick::Axis::X);
            // float y = sf::Joystick::getAxisPosition(0, sf::Joystick::Axis::Y);
            // x = static_cast<int16_t>( x / 100.f * 32767.5f - 0.5f);
            // y = static_cast<int16_t>(-y / 100.f * 32767.5f - 0.5f);
            // x = (x > 0.f) ?  x / 32767.f * 100.f :  x / 32768.f * 100.f;
            // y = (y > 0.f) ? -y / 32767.f * 100.f : -y / 32768.f * 100.f;
            // std::cout << x << ' ' << y << '\n';

            // // triggers
            // XINPUT_STATE state;
            // XInputGetState(0, &state);
            // float left  = state.Gamepad.bLeftTrigger;
            // float right = state.Gamepad.bRightTrigger;
            // std::cout << left << ' ' << right << '\n';

            // fill window with color
            window.clear({64, 64, 64});

            // draw controller
            {
                using sf::Joystick::Axis;
                using sf::Joystick::getAxisPosition;
                using sf::Joystick::isButtonPressed;

                // index
                int index = 0;

                // spacing
                float space = 50.f;
                float d1    = space * 5.f;
                float d2    = d1 * 0.5f;
                float d3    = d2 * 0.5f;

                // colors
                sf::Color color_1(255, 255, 255);
                sf::Color color_2(  0, 170, 255);
                sf::Color color_3(128, 128, 128);

                // shapes
                static sf::RectangleShape rectangle({space, space});
                static sf::CircleShape    circle(space * 0.5f, 60);
                rectangle.setOrigin(rectangle.getGeometricCenter());
                circle   .setOrigin(circle   .getGeometricCenter());
                rectangle.setScale({1.f, 1.f});
                circle   .setScale({1.f, 1.f});

                // center
                sf::Vector2f center = window.getView().getSize() * 0.5f;

                // d-pad
                float x = center.x - d2;
                float y = center.y + d2;
                sf::Vector2f dpad(getAxisPosition(index, Axis::PovX), getAxisPosition(index, Axis::PovY));
                rectangle.setPosition({x, y});         rectangle.setFillColor(color_1);                           window.draw(rectangle);
                rectangle.setPosition({x - space, y}); rectangle.setFillColor(dpad.x < -1.f ? color_2 : color_1); window.draw(rectangle);
                rectangle.setPosition({x + space, y}); rectangle.setFillColor(dpad.x >  1.f ? color_2 : color_1); window.draw(rectangle);
                rectangle.setPosition({x, y - space}); rectangle.setFillColor(dpad.y >  1.f ? color_2 : color_1); window.draw(rectangle);
                rectangle.setPosition({x, y + space}); rectangle.setFillColor(dpad.y < -1.f ? color_2 : color_1); window.draw(rectangle);

                // buttons
                x = center.x + d1;
                y = center.y;
                circle.setPosition({x, y + space}); circle.setFillColor(isButtonPressed(index, 0) ? color_2 : color_1); window.draw(circle);
                circle.setPosition({x + space, y}); circle.setFillColor(isButtonPressed(index, 1) ? color_2 : color_1); window.draw(circle);
                circle.setPosition({x - space, y}); circle.setFillColor(isButtonPressed(index, 2) ? color_2 : color_1); window.draw(circle);
                circle.setPosition({x, y - space}); circle.setFillColor(isButtonPressed(index, 3) ? color_2 : color_1); window.draw(circle);

                // stick bounds
                x = center.x;
                circle.setScale({3.f, 3.f});
                circle.setFillColor(color_3);
                circle.setPosition({x - d1, y     }); window.draw(circle);
                circle.setPosition({x + d2, y + d2}); window.draw(circle);

                // stick caps
                float scale = space * 0.5f;
                sf::Vector2f stick_L(getAxisPosition(index, Axis::X) * 0.01f, getAxisPosition(index, Axis::Y) * 0.01f);
                sf::Vector2f stick_R(getAxisPosition(index, Axis::U) * 0.01f, getAxisPosition(index, Axis::V) * 0.01f);
                if (float length = stick_L.length(); length > 1.f) stick_L /= length;
                if (float length = stick_R.length(); length > 1.f) stick_R /= length;
                circle.setScale({2.f, 2.f});
                circle.setPosition({x - d1 + stick_L.x*scale, y      + stick_L.y*scale}); circle.setFillColor(isButtonPressed(index, 8) ? color_2 : color_1); window.draw(circle);
                circle.setPosition({x + d2 + stick_R.x*scale, y + d2 + stick_R.y*scale}); circle.setFillColor(isButtonPressed(index, 9) ? color_2 : color_1); window.draw(circle);

                // back & start
                rectangle.setScale({0.75f, 0.5f});
                rectangle.setPosition({x - d3, y}); rectangle.setFillColor(isButtonPressed(index, 6) ? color_2 : color_1); window.draw(rectangle);
                rectangle.setPosition({x + d3, y}); rectangle.setFillColor(isButtonPressed(index, 7) ? color_2 : color_1); window.draw(rectangle);
            
                // LR buttons
                y = y - d2;
                rectangle.setScale({3.f, 0.5f});
                rectangle.setPosition({x - d1, y}); rectangle.setFillColor(isButtonPressed(index, 4) ? color_2 : color_1); window.draw(rectangle);
                rectangle.setPosition({x + d1, y}); rectangle.setFillColor(isButtonPressed(index, 5) ? color_2 : color_1); window.draw(rectangle);

                // LR triggers
                y -= space;
                XINPUT_STATE state;
                XInputGetState(index, &state);
                float trigger_L = state.Gamepad.bLeftTrigger  / 255.f;
                float trigger_R = state.Gamepad.bRightTrigger / 255.f;
                rectangle.setFillColor(color_1);
                rectangle.setOrigin({space * 0.5f, space});
                rectangle.setPosition({x - d1, y}); rectangle.setScale({0.5f, 1.f - trigger_L*0.5f}); window.draw(rectangle);
                rectangle.setPosition({x + d1, y}); rectangle.setScale({0.5f, 1.f - trigger_R*0.5f}); window.draw(rectangle);
            }

            // display current frame
            window.display();
        }
    }

    // program ends successfully
    return 0;
}