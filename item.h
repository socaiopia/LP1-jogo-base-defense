#ifndef ITEM_H
#define ITEM_H

#include <SFML/Graphics.hpp>

enum class TipoItem { Municao, Vida };

class Item {
private:
    sf::RectangleShape corpo;
    TipoItem tipo;
    sf::Vector2f posicao;
    
    float tempoDeVida;
    float tempoMaximo;
    bool deveDestruir;

public:
    Item(sf::Vector2f posicaoInicial, TipoItem tipoSorteado);

    void update(float deltaTime);
    void render(sf::RenderWindow& window);

    TipoItem getTipo() const;
    bool getDeveDestruir() const;
    sf::FloatRect getBounds() const; // Para colisão com o Herói
};

#endif