#pragma once
#include <SFML/Graphics.hpp>
#include "imgui.h"

class VisualStructure {
public:
    virtual ~VisualStructure() {}
    virtual void draw(sf::RenderWindow& window) = 0;
    virtual void renderGUI() = 0;
};