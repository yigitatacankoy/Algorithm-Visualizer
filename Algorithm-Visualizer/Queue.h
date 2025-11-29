#pragma once
#include "VisualStructure.h"
#include "VisualNode.h"
#include <iostream>
#include <cmath>

class Queue : public VisualStructure {
private:
    VisualNode* front = nullptr;
    VisualNode* rear = nullptr;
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
        VisualNode* curr = front;
        int index = 0;

        while (curr != nullptr) {
            float newX = START_X + (index * GAP);
            sf::Vector2f newPos = { newX, START_Y };
            curr->setPosition(newPos);

            curr = curr->next;
            index++;
        }
    }

public:
    Queue(sf::Font& f) : font(f) {}

    ~Queue() {
        while (front != nullptr) {
            VisualNode* temp = front;
            front = front->next;
            delete temp;
        }
    }

    void enqueue(int val) {
        VisualNode* newNode = new VisualNode(val, font, 0.f, 0.f, NodeType::CIRCLE);
        newNode->next = nullptr;

        if (front == nullptr) {
            front = newNode;
            rear = newNode;
        }
        else {
            rear->next = newNode;
            rear = newNode;
        }

        reorganize();
    }

    void dequeue() {
        if (front == nullptr) return;

        VisualNode* temp = front;
        front = front->next;

        if (front == nullptr) {
            rear = nullptr;
        }

        delete temp;
        reorganize();
    }

    void draw(sf::RenderWindow& window) override {
        VisualNode* temp = front;
        while (temp != nullptr) {
            temp->render(window);

            if (temp->next != nullptr) {
                drawArrow(window, temp->getPosition(), temp->next->getPosition());
            }

            temp = temp->next;
        }
    }

    void renderGUI() override {
        ImGui::Text("Queue Islemleri (FIFO)");

        static int inputVal = 0;
        ImGui::InputInt("Deger", &inputVal);

        if (ImGui::Button("Enqueue (Ekle)")) {
            enqueue(inputVal);
        }

        if (ImGui::Button("Dequeue (Cikar)")) {
            dequeue();
        }

        if (front != nullptr) {
            ImGui::Text("Front (Bas): %d", front->value);
            ImGui::Text("Rear (Son): %d", rear->value);
        }
        else {
            ImGui::Text("Queue Bos");
        }
    }
};