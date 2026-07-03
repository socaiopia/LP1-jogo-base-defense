#include "heroi.h"
#include <cmath>

Heroi::Heroi() {
    vida = 100;
    municao = 30; 
    velocidade = 200.f; 

    posicaoAtual = sf::Vector2f(400.f, 300.f); 
    destino = posicaoAtual;

    corpo.setRadius(20.f); 
    corpo.setFillColor(sf::Color(255, 105, 180));
    corpo.setOrigin({20.f, 20.f}); 
    corpo.setPosition(posicaoAtual);
}

void Heroi::definirDestino(sf::Vector2f novoDestino) {
    destino = novoDestino;
}

void Heroi::update(float deltaTime) {
    sf::Vector2f direcao = destino - posicaoAtual;
    float distancia = std::sqrt(direcao.x * direcao.x + direcao.y * direcao.y);

    if (distancia > 2.f) {
        direcao /= distancia; 
        posicaoAtual += direcao * velocidade * deltaTime;
        corpo.setPosition(posicaoAtual);
    }
}

void Heroi::render(sf::RenderWindow& window) {
    window.draw(corpo);
}

sf::Vector2f Heroi::getPosicao() const {
    return posicaoAtual;
}

int Heroi::getMunicao() const {
    return municao;
}

bool Heroi::temMunicao() const {
    return municao > 0;
}

void Heroi::gastarMunicao() {
    if (municao > 0) {
        municao--;
    }
}
void Heroi::curar(int quantidade) {
    vida += quantidade;
    if (vida > 100) vida = 100; // Limita ao máximo de 100 de HP
}

void Heroi::ganharMunicao(int quantidade) {
    municao += quantidade;
}
sf::FloatRect Heroi::getBounds() const {
    return corpo.getGlobalBounds(); 
}