#pragma once
#include <SFML/Graphics.hpp>
#include <string>

enum NodeType {
    CIRCLE,
    RECTANGLE
};

struct VisualNode {
    int value;
    VisualNode* next = nullptr;

    NodeType type;
    sf::CircleShape circle;
    sf::RectangleShape rect;
    sf::Text text;

    VisualNode(int val, const sf::Font& font, float x, float y, NodeType t = CIRCLE) : text(font) {
        value = val;
        type = t;

        text.setString(std::to_string(val));
        text.setCharacterSize(20);
        text.setFillColor(sf::Color::White);
        sf::FloatRect textBounds = text.getLocalBounds();
        text.setOrigin({ textBounds.size.x / 2.f, textBounds.size.y / 2.f });
        text.setPosition({ x, y });

        if (type == CIRCLE) {
            circle.setRadius(25.f);
            circle.setFillColor(sf::Color(50, 150, 250));
            circle.setOutlineThickness(2.f);
            circle.setOutlineColor(sf::Color::White);
            circle.setOrigin({ 25.f, 25.f });
            circle.setPosition({ x, y });
        }
        else if (type == RECTANGLE) {
            rect.setSize({ 200.f, 40.f });
            rect.setFillColor(sf::Color(255, 100, 100));
            rect.setOutlineThickness(2.f);
            rect.setOutlineColor(sf::Color::White);

            rect.setOrigin({ 100.f, 20.f });
            rect.setPosition({ x, y });
        }
    }

    void setPosition(sf::Vector2f pos) {
        if (type == CIRCLE) circle.setPosition(pos);
        else rect.setPosition(pos);
        text.setPosition(pos);
    }

    void render(sf::RenderWindow& window) {
        if (type == CIRCLE) window.draw(circle);
        else window.draw(rect);

        window.draw(text);
    }

    sf::Vector2f getPosition() {
        if (type == CIRCLE) return circle.getPosition();
        else return rect.getPosition();
    }
};