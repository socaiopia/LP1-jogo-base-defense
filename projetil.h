#ifndef PROJETIL_H
#define PROJETIL_H

#include <SFML/Graphics.hpp>

class Projetil {
private:
    sf::CircleShape corpo;
    sf::Vector2f direcao;
    float velocidade;
    float distanciaPercorrida;
    float alcanceMaximo;
    bool deveDestruir;

public:
    Projetil(sf::Vector2f posicaoInicial, sf::Vector2f posicaoMouse);
    
    void update(float deltaTime);
    void render(sf::RenderWindow& window);
    
    bool getDeveDestruir() const;
    sf::FloatRect getBounds() const; // Para detectar colisão com inimigos depois
};

#endif