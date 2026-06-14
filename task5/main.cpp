#include <SFML/Graphics.hpp>
#include <string>
#include "tree.hpp"

int main() {
    const unsigned int width = 800;
    const unsigned int height = 800;
    
    sf::RenderWindow window(sf::VideoMode(width, height), "Дерево Пифагора");
    window.setFramerateLimit(60);

    float baseSize = 150.f;
    // Идеальное центрирование по горизонтали
    sf::Vector2f startPos((width - baseSize) / 2.f, height - 50.f);
    
    int currentDepth = 10; // Стартовая глубина
    tree myTree(currentDepth, startPos, baseSize);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            
            // Обработка нажатий клавиш для изменения глубины
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Up) {
                    if (currentDepth < 15) { // Ограничитель сверху, чтобы не лагало
                        currentDepth++;
                        myTree.setDepth(currentDepth);
                    }
                }
                else if (event.key.code == sf::Keyboard::Down) {
                    if (currentDepth > 1) { // Ограничитель снизу
                        currentDepth--;
                        myTree.setDepth(currentDepth);
                    }
                }
            }
        }

        // Обновляем заголовок окна, чтобы видеть текущую глубину
        window.setTitle("Pythagoras Tree | Depth: " + std::to_string(currentDepth) + " (Use UP/DOWN arrows)");

        window.clear(sf::Color(240, 248, 255)); // Светлый фон
        
        myTree.draw(window);
        
        window.display();
    }

    return 0;
}