#ifndef HEROI_H
#define HEROI_H

#include <SFML/Graphics.hpp>

class Heroi {
private:
    sf::CircleShape corpo;     
    sf::Vector2f posicaoAtual;
    sf::Vector2f destino;
    float velocidade;
    int vida;
    int municao;

public:
    Heroi();
    void definirDestino(sf::Vector2f novoDestino);
    void update(float deltaTime);
    void render(sf::RenderWindow& window);
    sf::Vector2f getPosicao() const;
    int getMunicao() const;
    bool temMunicao() const;
    void gastarMunicao();
    void curar(int quantidade);
    void ganharMunicao(int quantidade);

    
    sf::FloatRect getBounds() const;
};
#endif