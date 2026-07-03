#include "item.h"

Item::Item(sf::Vector2f posicaoInicial, TipoItem tipoSorteado) {
    tipo = tipoSorteado;
    posicao = posicaoInicial;
    tempoDeVida = 0.f;
    tempoMaximo = 6.0f; // O item some após 6 segundos no chão
    deveDestruir = false;

    corpo.setSize({20.f, 20.f});
    corpo.setOrigin({10.f, 10.f});
    corpo.setPosition(posicao);

    if (tipo == TipoItem::Municao) {
        corpo.setFillColor(sf::Color(100, 0, 150)); // Roxo escuro do vídeo
        corpo.setOutlineThickness(1.5f);
        corpo.setOutlineColor(sf::Color::White);
    } else {
        corpo.setFillColor(sf::Color::Green); // Caixa de vida verde
        corpo.setOutlineThickness(1.5f);
        corpo.setOutlineColor(sf::Color::White);
    }
}

void Item::update(float deltaTime) {
    tempoDeVida += deltaTime;
    if (tempoDeVida >= tempoMaximo) {
        deveDestruir = true;
    }
}

void Item::render(sf::RenderWindow& window) {
    window.draw(corpo);
}

TipoItem Item::getTipo() const { return tipo; }
bool Item::getDeveDestruir() const { return deveDestruir; }
sf::FloatRect Item::getBounds() const { return corpo.getGlobalBounds(); }