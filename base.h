#ifndef BASE_H
#define BASE_H

#include <SFML/Graphics.hpp>

class Base {
private:
    sf::RectangleShape corpo;
    sf::Vector2f posicao;
    float vida;
    float vidaMaxima;

public:
    Base();
    void tomarDano(float quantidade);
    void regenerar(float quantidade);
    
    
    sf::Vector2f getPosicao() const;
    float getVida() const;
    sf::FloatRect getBounds() const; // Para detectar colisões

    void update(float deltaTime);
    void render(sf::RenderWindow& window);
};

#endif