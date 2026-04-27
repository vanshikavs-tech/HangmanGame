#include <SFML/Graphics.hpp>
#include <iostream>
#include <cctype>
#include "Word/WordManager.hpp"

int main() {
    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(800, 600)), "Hangman");

    WordManager wm;
    wm.loadWords("Assets/words.txt");
    wm.chooseRandomWord();

    sf::Font font;
    if (!font.openFromFile("Assets/fonts/Roboto-Regular.ttf")) {
        std::cout << "Font failed\n";
        return -1;
    }

    // WORD TEXT
    sf::Text wordText(font, "", 50);
    wordText.setFillColor(sf::Color::White);
    wordText.setPosition(sf::Vector2f(200.f, 300.f));

    // LIVES TEXT
    sf::Text livesText(font, "", 25);
    livesText.setPosition(sf::Vector2f(20.f, 20.f));

    // RESULT TEXT
    sf::Text resultText(font, "", 25);

    // PLAY AGAIN BUTTON
    sf::RectangleShape playAgainBtn(sf::Vector2f(200.f, 50.f));
    playAgainBtn.setPosition(sf::Vector2f(220.f, 520.f));
    playAgainBtn.setFillColor(sf::Color(50, 50, 80));

    sf::Text playAgainText(font, "Play Again", 25);
    playAgainText.setPosition(sf::Vector2f(245.f, 530.f));

    while (window.isOpen()) {
        while (auto event = window.pollEvent()) {

            if (event->is<sf::Event::Closed>())
                window.close();

            // KEY INPUT
            if (event->is<sf::Event::TextEntered>()) {
                auto textEvent = event->getIf<sf::Event::TextEntered>();

                if (textEvent) {
                    char c = static_cast<char>(textEvent->unicode);

                    if (std::isalpha(c) && !wm.isGameOver() && !wm.isComplete()) {
                        c = std::toupper(c);
                        wm.guessLetter(c);
                    }
                }
            }

            // MOUSE CLICK
            if (event->is<sf::Event::MouseButtonPressed>()) {
                auto mouse = event->getIf<sf::Event::MouseButtonPressed>();

                if (mouse && mouse->button == sf::Mouse::Button::Left) {
                    sf::Vector2f mousePos(mouse->position.x, mouse->position.y);

                    if (playAgainBtn.getGlobalBounds().contains(mousePos)) {
                        wm.chooseRandomWord(); // reset
                    }
                }
            }
        }

        // HOVER EFFECT
        if (playAgainBtn.getGlobalBounds().contains(
                sf::Vector2f(sf::Mouse::getPosition(window)))) {
            playAgainBtn.setFillColor(sf::Color(80, 80, 120));
        } else {
            playAgainBtn.setFillColor(sf::Color(50, 50, 80));
        }

        // WORD DISPLAY WITH SPACES
        std::string display = "";
        for (char c : wm.getHiddenWord()) {
            display += c;
            display += ' ';
        }
        wordText.setString(display);

        // LIVES
        int lives = wm.getLives();
        livesText.setString("Lives: " + std::to_string(lives));

        // RESULT TEXT
        if (wm.isComplete()) {
            resultText.setString("YOU WIN");
            resultText.setFillColor(sf::Color::Green);
            resultText.setPosition(sf::Vector2f(480.f, 530.f));
        }
        else if (wm.isGameOver()) {
            resultText.setString("YOU LOSE");
            resultText.setFillColor(sf::Color::Red);
            resultText.setPosition(sf::Vector2f(480.f, 530.f));
        }
        else {
            resultText.setString("");
        }

        window.clear(sf::Color(20, 20, 40));

        window.draw(wordText);
        window.draw(livesText);

        // =========================
        // 🎯 HANGMAN DRAWING
        // =========================

        // HEAD
        if (lives <= 5) {
            sf::CircleShape head(25.f);
            head.setPosition(sf::Vector2f(380.f, 120.f));
            head.setFillColor(sf::Color::White);
            window.draw(head);
        }

        // BODY
        if (lives <= 4) {
            sf::RectangleShape body(sf::Vector2f(5.f, 80.f));
            body.setPosition(sf::Vector2f(400.f, 150.f));
            body.setFillColor(sf::Color::White);
            window.draw(body);
        }

        // LEFT ARM
        if (lives <= 3) {
            sf::RectangleShape arm(sf::Vector2f(50.f, 5.f));
            arm.setPosition(sf::Vector2f(350.f, 170.f));
            arm.setFillColor(sf::Color::White);
            window.draw(arm);
        }

        // RIGHT ARM
        if (lives <= 2) {
            sf::RectangleShape arm(sf::Vector2f(50.f, 5.f));
            arm.setPosition(sf::Vector2f(400.f, 170.f));
            arm.setFillColor(sf::Color::White);
            window.draw(arm);
        }

        // LEFT LEG
        if (lives <= 1) {
            sf::RectangleShape leg(sf::Vector2f(5.f, 60.f));
            leg.setPosition(sf::Vector2f(390.f, 230.f));
            leg.setFillColor(sf::Color::White);
            window.draw(leg);
        }

        // RIGHT LEG
        if (lives <= 0) {
            sf::RectangleShape leg(sf::Vector2f(5.f, 60.f));
            leg.setPosition(sf::Vector2f(410.f, 230.f));
            leg.setFillColor(sf::Color::White);
            window.draw(leg);
        }

        // =========================

        if (wm.isGameOver() || wm.isComplete()) {
            window.draw(playAgainBtn);
            window.draw(playAgainText);
            window.draw(resultText);
        }

        window.display();
    }

    return 0;
}