#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <imgui-SFML.h>
#include <iostream>

#include "LinkedList.h"
#include "Stack.h"
#include "Queue.h"

int main() {
    sf::RenderWindow window(sf::VideoMode({ 1280, 720 }), "ODTU Algo Visualizer");
    window.setFramerateLimit(60);

    if (!ImGui::SFML::Init(window)) return -1;

    sf::Font font;
    if (!font.openFromFile("C:\\Windows\\Fonts\\arial.ttf")) {
        if (!font.openFromFile("C:\\Windows\\Fonts\\segoeui.ttf")) {
            std::cout << "Font yuklenemedi!" << std::endl;
            return -1;
        }
    }

    VisualStructure* currentStructure = new LinkedList(font);

    std::string currentName = "Linked List";

    sf::Clock deltaClock;

    while (window.isOpen()) {
        sf::Time dt = deltaClock.restart();

        while (const std::optional event = window.pollEvent()) {
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        ImGui::SFML::Update(window, dt);

        ImGui::Begin("Kontrol Paneli");

        ImGui::Text("Veri Yapisi Sec:");

        if (ImGui::Button("Linked List")) {
            delete currentStructure;
            currentStructure = new LinkedList(font);
            currentName = "Linked List";
        }

        ImGui::SameLine();

        if (ImGui::Button("Stack (Yigin)")) {
            delete currentStructure;
            currentStructure = new Stack(font);
            currentName = "Stack";
        }

        ImGui::SameLine();

        if (ImGui::Button("Queue (Kuyruk)")) {
            delete currentStructure;
            currentStructure = new Queue(font);
            currentName = "Queue";
        }

        ImGui::Separator();
        ImGui::Spacing();

        ImGui::Text("Aktif Yapi: %s", currentName.c_str());
        ImGui::Separator();

        if (currentStructure != nullptr) {
            currentStructure->renderGUI();
        }

        ImGui::End();

        window.clear(sf::Color(30, 30, 30));

        if (currentStructure != nullptr) {
            currentStructure->draw(window);
        }

        ImGui::SFML::Render(window);
        window.display();
    }

    ImGui::SFML::Shutdown();
    delete currentStructure;

    return 0;
}