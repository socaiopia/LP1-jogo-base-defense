#include "inimigo.h"
#include <cmath>

Inimigo::Inimigo(sf::Vector2f posicaoInicial) {
    posicao = posicaoInicial;
    velocidade = 100.f; // Inimigos andam mais devagar que o herói
    vida = 30.f;       // Morre com 3 tiros

    intervaloTiro = 2.0f; // Atira a cada 2 segundos
    tempoUltimoTiro = 0.f;

    corpo.setRadius(15.f);
    corpo.setFillColor(sf::Color(200, 0, 0)); // Vermelho escuro
    corpo.setOrigin({15.f, 15.f});
    corpo.setPosition(posicao);
}

void Inimigo::update(float deltaTime, sf::Vector2f posicaoBase) {
    // 1. Movimentação em direção à Base
    sf::Vector2f direcao = posicaoBase - posicao;
    float distancia = std::sqrt(direcao.x * direcao.x + direcao.y * direcao.y);

    if (distancia > 5.f) {
        direcao /= distancia; // Normaliza o vetor
        posicao += direcao * velocidade * deltaTime;
        corpo.setPosition(posicao);
    }

    // 2. Acumula o tempo para o sistema de tiro dele
    tempoUltimoTiro += deltaTime;
}

void Inimigo::render(sf::RenderWindow& window) {
    window.draw(corpo);
}

sf::Vector2f Inimigo::getPosicao() const { return posicao; }
sf::FloatRect Inimigo::getBounds() const { return corpo.getGlobalBounds(); }

void Inimigo::tomarDano(float dano) {
    vida -= dano;
}

bool Inimigo::estaMorto() const {
    return vida <= 0.f;
}
bool Inimigo::podeAtirar() {
    if (tempoUltimoTiro >= intervaloTiro) {
        tempoUltimoTiro = 0.f; // Reseta o cronômetro interno dele
        return true;
    }
    return false;
}