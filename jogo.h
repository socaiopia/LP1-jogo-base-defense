#ifndef JOGO_H
#define JOGO_H

#include <SFML/Graphics.hpp>
#include <list>
#include "heroi.h"
#include "base.h"
#include "projetil.h"
#include "inimigo.h"
#include "item.h"

enum class EstadoJogo { Jogando, Pausado, GameOver, Vitoria };

class Jogo {
private:
    sf::RenderWindow window;
    Heroi heroi;
    Base base;
    sf::Clock relogio;

    // LISTAS ENCADEADAS
    std::list<Projetil> projeteis;
    std::list<Projetil> projeteisInimigos; 
    std::list<Inimigo> inimigos;
    std::list<Item> itens;

    float tempoProximoSpawn;
    float intervaloSpawn;
    float tempoSobrevivido;
    float tempoParaVencer = 60.f;
    

    sf::Font fonte;
    sf::Text textoHUD;
    sf::Text textoMenu;

    EstadoJogo estadoAtual;

    void processEvents();
    void update(float deltaTime);
    void render();
    void spawnInimigo();
    void atualizarHUD();
    void reiniciarJogo();

public:
    Jogo();
    void run();
};

#endif