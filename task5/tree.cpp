#include "tree.hpp"
#include <algorithm>

tree::tree(int depth, sf::Vector2f start, float size)
    : maxDepth(depth), startPos(start), baseSize(size) {}

void tree::setDepth(int newDepth) {
    maxDepth = newDepth;
}

void tree::drawRecursive(sf::RenderTarget& target, sf::Vector2f A, sf::Vector2f B, int depth, sf::Color color) const {
    if (depth == 0) {
        return;
    }

    sf::Vector2f AB = B - A;
    sf::Vector2f AD(AB.y, -AB.x);
    
    sf::Vector2f D = A + AD;
    sf::Vector2f C = B + AD;

    sf::ConvexShape square(4);
    square.setPoint(0, A);
    square.setPoint(1, B);
    square.setPoint(2, C);
    square.setPoint(3, D);
    square.setFillColor(color);
    
    // ИСПРАВЛЕНИЕ "КРИВИЗНЫ": убираем обводку, иначе на малых размерах она сливается в чёрное пятно
    square.setOutlineThickness(0.f); 
    
    target.draw(square);

    sf::Vector2f DC = C - D;
    sf::Vector2f M = (C + D) * 0.5f;
    
    sf::Vector2f ME = sf::Vector2f(DC.y, -DC.x) * 0.5f;
    sf::Vector2f E = M + ME;

    // Плавный переход цвета
    sf::Color nextColor = color;
    nextColor.r = std::max(0, static_cast<int>(color.r) - 15);
    nextColor.g = std::min(255, static_cast<int>(color.g) + 20);
    nextColor.b = std::min(255, static_cast<int>(color.b) + 10);

    drawRecursive(target, D, E, depth - 1, nextColor);
    drawRecursive(target, E, C, depth - 1, nextColor);
}

void tree::draw(sf::RenderTarget& target) const {
    sf::Vector2f A = startPos;
    sf::Vector2f B = startPos + sf::Vector2f(baseSize, 0.f);
    
    sf::Color initialColor(139, 69, 19); 
    
    drawRecursive(target, A, B, maxDepth, initialColor);
}