#ifndef INIMIGO_H
#define INIMIGO_H

#include <SFML/Graphics.hpp>

class Inimigo {
private:
    sf::CircleShape corpo;
    sf::Vector2f posicao;
    float velocidade;
    float vida;
    
    float tempoUltimoTiro;
    float intervaloTiro; // De quantos em quantos segundos ele atira

public:
    Inimigo(sf::Vector2f posicaoInicial);

    void update(float deltaTime, sf::Vector2f posicaoBase);
    void render(sf::RenderWindow& window);

    sf::Vector2f getPosicao() const;
    sf::FloatRect getBounds() const; // Para colisão com os tiros do jogador
    void tomarDano(float dano);
    bool podeAtirar();
    bool estaMorto() const;
};

#endif