#pragma once
#include "VisualStructure.h"
#include "VisualNode.h"
#include <iostream>
#include <cmath>

class LinkedList : public VisualStructure {
private:
    VisualNode* head = nullptr;
    sf::Font& font;

    const float START_X = 100.f;
    const float START_Y = 300.f;
    const float GAP = 100.f;

    void drawArrow(sf::RenderWindow& window, sf::Vector2f start, sf::Vector2f end) {
        float dx = end.x - start.x;
        float dy = end.y - start.y;
        float rotation = std::atan2(dy, dx);
        float length = std::sqrt(dx * dx + dy * dy);

        float offset = 30.f;

        if (length < offset * 2) {
            return;
        }

        sf::Vector2f startOffset(std::cos(rotation) * offset, std::sin(rotation) * offset);
        sf::Vector2f lineStart = start + startOffset;
        sf::Vector2f lineEnd = end - startOffset;

        sf::Vertex line[] = {
            sf::Vertex(lineStart, sf::Color::White),
            sf::Vertex(lineEnd, sf::Color::White)
        };

        window.draw(line, 2, sf::PrimitiveType::Lines);

        sf::CircleShape arrowHead(8.f, 3);
        arrowHead.setFillColor(sf::Color::White);
        arrowHead.setOrigin({ 8.f, 4.f });
        arrowHead.setPosition(lineEnd);

        arrowHead.setRotation(sf::radians(rotation) + sf::degrees(90.f));

        window.draw(arrowHead);
    }

    void reorganize() {
        VisualNode* curr = head;
        int index = 0;

        while (curr != nullptr) {
            float newX = START_X + index * GAP;
            sf::Vector2f newPosition = { newX, START_Y };

            curr->setPosition(newPosition);

            curr = curr->next;
            index += 1;
        }
    }

public:
    LinkedList(sf::Font& f) : font(f) {}

    ~LinkedList() {
        VisualNode* curr = head;
        while (curr != nullptr) {
            VisualNode* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
        head = nullptr;
    }

    void append(int val) {
        VisualNode* newNode = new VisualNode(val, font, 0.f, 0.f);

        VisualNode* curr = head;

        if (head == NULL) {
            head = newNode;
            newNode->next = NULL;
        }
        else {
            while (curr->next != NULL) {
                curr = curr->next;
            }
            curr->next = newNode;
            newNode->next = NULL;
        }

        reorganize();
    }

    void remove(int val) {
        if (head == NULL) {
            return;
        }
        VisualNode* curr = head;

        if (head->value == val) {
            VisualNode* temp = head;
            head = head->next;
            delete(temp);
            reorganize();
            return;
        }

        while (curr->next != NULL) {
            if (curr->next->value == val) {
                VisualNode* temp = curr->next;
                curr->next = curr->next->next;
                delete(temp);
                reorganize();
                return;
            }
            curr = curr->next;
        }
    }

    void draw(sf::RenderWindow& window) override {
        VisualNode* temp = head;
        while (temp != nullptr) {
            temp->render(window);

            if (temp->next != NULL) {
                drawArrow(window, temp->getPosition(), temp->next->getPosition());
            }

            temp = temp->next;
        }
    }

    void renderGUI() override {
        ImGui::Text("Linked List Islemleri");

        static int inputVal = 0;
        ImGui::InputInt("Deger", &inputVal);

        if (ImGui::Button("Sona Ekle (Append)")) {
            append(inputVal);
        }

        if (ImGui::Button("Sil (Remove)")) {
            remove(inputVal);
        }
    }
};