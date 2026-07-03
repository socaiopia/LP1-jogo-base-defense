#include "projetil.h"
#include <cmath>

Projetil::Projetil(sf::Vector2f posicaoInicial, sf::Vector2f posicaoMouse) {
    velocidade = 500.f;        // Velocidade da bala
    alcanceMaximo = 400.f;     // Alcance limite do tiro 
    distanciaPercorrida = 0.f;
    deveDestruir = false;

    // Configura o visual da bala (um pequeno círculo roxo)
    corpo.setRadius(4.f);
    corpo.setFillColor(sf::Color(75, 0, 130));
    corpo.setOrigin({4.f, 4.f});
    corpo.setPosition(posicaoInicial);

    // Calcula o vetor de direção em direção ao mouse
    sf::Vector2f vetorDirecao = posicaoMouse - posicaoInicial;
    float comprimento = std::sqrt(vetorDirecao.x * vetorDirecao.x + vetorDirecao.y * vetorDirecao.y);

    if (comprimento != 0.f) {
        direcao = vetorDirecao / comprimento; // Normaliza o vetor
    } else {
        direcao = sf::Vector2f(1.f, 0.f); // Direção padrão caso clique em cima do herói
    }
}

void Projetil::update(float deltaTime) {
    // Move o projétil na direção calculada
    sf::Vector2f deslocamento = direcao * velocidade * deltaTime;
    corpo.move(deslocamento);

    // Calcula quanta distância a bala já andou
    float distanciaDesteFrame = std::sqrt(deslocamento.x * deslocamento.x + deslocamento.y * deslocamento.y);
    distanciaPercorrida += distanciaDesteFrame;

    // Se passou do alcance máximo, marca para ser deletado
    if (distanciaPercorrida >= alcanceMaximo) {
        deveDestruir = true;
    }
}

void Projetil::render(sf::RenderWindow& window) {
    window.draw(corpo);
}

bool Projetil::getDeveDestruir() const { return deveDestruir; }
sf::FloatRect Projetil::getBounds() const { return corpo.getGlobalBounds(); }