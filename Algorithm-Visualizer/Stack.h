#pragma once
#include "VisualStructure.h"
#include "VisualNode.h"
#include <iostream>

class Stack : public VisualStructure {
private:
    VisualNode* top = nullptr;
    sf::Font& font;

    const float START_X = 640.f;
    const float START_Y = 650.f;
    const float BLOCK_HEIGHT = 40.f;
    const float GAP = 5.f;

    void reorganize() {
        VisualNode* curr = top;
        int index = 0;

        while (curr != nullptr) {
            float newY = START_Y - (index * (BLOCK_HEIGHT + GAP));

            curr->setPosition({ START_X, newY });

            curr = curr->next;
            index++;
        }
    }

public:
    Stack(sf::Font& f) : font(f) {}

    ~Stack() {
        while (top != nullptr) {
            VisualNode* temp = top;
            top = top->next;
            delete temp;
        }
    }

    void push(int val) {
        VisualNode* newNode = new VisualNode(val, font, 0.f, 0.f, NodeType::RECTANGLE);

        if (top == NULL) {
            top = newNode;
            newNode->next = NULL;
        }
        else {
            newNode->next = top;
            top = newNode;
        }

        reorganize();
    }

    void pop() {
        if (top == nullptr) return;

        VisualNode* temp = top;
        top = top->next;
        delete(temp);

        reorganize();
    }

    void draw(sf::RenderWindow& window) override {
        sf::RectangleShape container;
        container.setSize({ 220.f, 600.f });
        container.setOrigin({ 110.f, 600.f });
        container.setPosition({ START_X, START_Y + 25.f });
        container.setFillColor(sf::Color::Transparent);
        container.setOutlineColor(sf::Color(100, 100, 100));
        container.setOutlineThickness(5.f);

        window.draw(container);

        VisualNode* temp = top;
        while (temp != NULL) {
            temp->render(window);
            temp = temp->next;
        }
    }

    void renderGUI() override {
        ImGui::Text("Stack Islemleri (LIFO)");

        static int inputVal = 0;
        ImGui::InputInt("Deger", &inputVal);

        if (ImGui::Button("Push (Ekle)")) {
            push(inputVal);
        }

        if (ImGui::Button("Pop (Cikar)")) {
            pop();
        }

        if (top != nullptr) {
            ImGui::Text("Top Degeri: %d", top->value);
        }
        else {
            ImGui::Text("Stack Bos");
        }
    }
};