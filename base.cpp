#include "base.h"

Base::Base() {
    vidaMaxima = 100.f;
    vida = vidaMaxima;

    // Um quadrado de 120x120 pixels
    corpo.setSize(sf::Vector2f(120.f, 120.f));
    corpo.setFillColor(sf::Color(128, 128, 128)); // Cinza de pedra
    corpo.setOutlineThickness(3.f);
    corpo.setOutlineColor(sf::Color::White); // Borda branca
    
    // Centraliza o pivô e coloca no centro da janela (1280/2 = 640, 720/2 = 360)
    corpo.setOrigin({40.f, 40.f});
    posicao = sf::Vector2f(640.f, 360.f);
    corpo.setPosition(posicao);
}

void Base::tomarDano(float quantidade) {
    vida -= quantidade;
    if (vida < 0.f) vida = 0.f;
}

void Base::regenerar(float quantidade) {
    vida += quantidade;
    if (vida > vidaMaxima) vida = vidaMaxima;
}

sf::Vector2f Base::getPosicao() const { return posicao; }
float Base::getVida() const { return vida; }
sf::FloatRect Base::getBounds() const { return corpo.getGlobalBounds(); }

void Base::update(float deltaTime) {
    // Se a base tomar muito dano, fica vermelho
    if (vida < 30.f) {
        corpo.setFillColor(sf::Color(150, 50, 50)); // Vermelho escuro/alerta
    } else {
        corpo.setFillColor(sf::Color(128, 128, 128));
    }
}

void Base::render(sf::RenderWindow& window) {
    window.draw(corpo);
}