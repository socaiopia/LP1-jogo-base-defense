#include "jogo.h"
#include <SFML/Graphics.hpp>
#include <cstdlib> 
#include <ctime>   
#include <cmath>
#include <iostream>

Jogo::Jogo() 
    : window(sf::VideoMode({1280, 720}), "Base Defense"),
      textoHUD(fonte),
      textoMenu(fonte)
{
    window.setFramerateLimit(60);
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    
    if (!fonte.openFromFile("/usr/share/fonts/noto/NotoSans-Regular.ttf")) {
        if (!fonte.openFromFile("/usr/share/fonts/dejavu/DejaVuSans.ttf")) {
            std::cout << "Erro ao carregar fonte do sistema!" << std::endl;
        }
    }

    textoHUD.setCharacterSize(24);          
    textoHUD.setFillColor(sf::Color::Black); 
    textoHUD.setPosition({20.f, 20.f});     

    textoMenu.setCharacterSize(50);
    textoMenu.setFillColor(sf::Color::Red);

    reiniciarJogo();
}

void Jogo::reiniciarJogo() {
    intervaloSpawn = 2.0f; 
    tempoProximoSpawn = 0.f;
    tempoSobrevivido = 0.f; // Garante o reset do tempo ao reiniciar
    estadoAtual = EstadoJogo::Jogando;

    projeteis.clear();
    projeteisInimigos.clear(); 
    inimigos.clear();
    itens.clear();

    heroi = Heroi();
    base = Base();
}

void Jogo::run() {
    while (window.isOpen()) {
        float deltaTime = relogio.restart().asSeconds();
        processEvents();
        
        if (estadoAtual == EstadoJogo::Jogando) {
            update(deltaTime);
        }
        
        render();
    }
}

void Jogo::processEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }

        if (const auto* keyEvent = event->getIf<sf::Event::KeyPressed>()) {
            // Tecla ESC controla o Pause
            if (keyEvent->code == sf::Keyboard::Key::Escape) {
                if (estadoAtual == EstadoJogo::Jogando) {
                    estadoAtual = EstadoJogo::Pausado;
                } else if (estadoAtual == EstadoJogo::Pausado) {
                    estadoAtual = EstadoJogo::Jogando;
                }
            }

            // Tecla R reinicia nas telas de Fim de Jogo (GameOver ou Vitória)
            if ((estadoAtual == EstadoJogo::GameOver || estadoAtual == EstadoJogo::Vitoria) && keyEvent->code == sf::Keyboard::Key::R) {
                reiniciarJogo();
            }

            // Tecla Q realiza o disparo do Herói
            if (estadoAtual == EstadoJogo::Jogando && keyEvent->code == sf::Keyboard::Key::Q) {
                if (heroi.temMunicao()) {
                    sf::Vector2i mousePosJanela = sf::Mouse::getPosition(window);
                    sf::Vector2f mousePosMundo = window.mapPixelToCoords(mousePosJanela);
                    
                    projeteis.push_back(Projetil(heroi.getPosicao(), mousePosMundo));
                    heroi.gastarMunicao(); 
                }
            }
        }

        if (estadoAtual == EstadoJogo::Jogando) {
            if (const auto* mouseButtonEvent = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouseButtonEvent->button == sf::Mouse::Button::Right) {
                    sf::Vector2f posicaoClique = sf::Vector2f(mouseButtonEvent->position);
                    heroi.definirDestino(posicaoClique);
                }
            }
        }
    }
}

void Jogo::spawnInimigo() {
    sf::Vector2f posicaoSpawn;
    int borda = std::rand() % 4;

    if (borda == 0) {
        posicaoSpawn.x = static_cast<float>(std::rand() % 1280);
        posicaoSpawn.y = -20.f;
    } else if (borda == 1) {
        posicaoSpawn.x = static_cast<float>(std::rand() % 1280);
        posicaoSpawn.y = 740.f;
    } else if (borda == 2) {
        posicaoSpawn.x = -20.f;
        posicaoSpawn.y = static_cast<float>(std::rand() % 720);
    } else {
        posicaoSpawn.x = 1300.f;
        posicaoSpawn.y = static_cast<float>(std::rand() % 720);
    }

    inimigos.push_back(Inimigo(posicaoSpawn));
}

void Jogo::atualizarHUD() {
    std::string stringHUD = "BASE HP: " + std::to_string(static_cast<int>(base.getVida())) +
                           "\nMUNICAO: " + std::to_string(heroi.getMunicao());
    textoHUD.setString(stringHUD);
}

void Jogo::update(float deltaTime) {
    heroi.update(deltaTime);
    base.update(deltaTime);
    
    // Incrementa e checa condição de vitória por tempo
    tempoSobrevivido += deltaTime;
    if (tempoSobrevivido >= tempoParaVencer) {
        estadoAtual = EstadoJogo::Vitoria;
        return;
    }

    // Checa condição de derrota
    if (base.getVida() <= 0.f) {
        estadoAtual = EstadoJogo::GameOver;
        return; 
    }

    tempoProximoSpawn += deltaTime;
    if (tempoProximoSpawn >= intervaloSpawn) {
        spawnInimigo();
        tempoProximoSpawn = 0.f;
        if (intervaloSpawn > 0.5f) {
            intervaloSpawn -= 0.02f;
        }
    }

    // 1. ATUALIZA PROJÉTEIS DO JOGADOR
    auto itProj = projeteis.begin();
    while (itProj != projeteis.end()) {
        itProj->update(deltaTime);
        if (itProj->getDeveDestruir()) {
            itProj = projeteis.erase(itProj);
        } else {
            ++itProj;
        }
    }

    // 2. ATUALIZA PROJÉTEIS DOS INIMIGOS
    auto itProjInim = projeteisInimigos.begin();
    while (itProjInim != projeteisInimigos.end()) {
        itProjInim->update(deltaTime);
        if (itProjInim->getDeveDestruir()) {
            itProjInim = projeteisInimigos.erase(itProjInim);
        } else {
            ++itProjInim;
        }
    }

    // 3. ATUALIZA INIMIGOS E ATIRA NO HERÓI
    for (auto& inimigo : inimigos) {
        inimigo.update(deltaTime, base.getPosicao());
        if (inimigo.podeAtirar()) {
            projeteisInimigos.push_back(Projetil(inimigo.getPosicao(), heroi.getPosicao()));
        }
    }

    // 4. ATUALIZA ITENS DO CHÃO
    auto itItem = itens.begin();
    while (itItem != itens.end()) {
        itItem->update(deltaTime);
        if (itItem->getDeveDestruir()) {
            itItem = itens.erase(itItem);
        } else {
            ++itItem;
        }
    }
    
    // COLISÃO: Bala do jogador acerta Inimigo
    auto itP = projeteis.begin();
    while (itP != projeteis.end()) {
        bool balaColidiu = false;
        auto itI = inimigos.begin();
        while (itI != inimigos.end()) {
            if (itP->getBounds().findIntersection(itI->getBounds()).has_value()) {
                itI->tomarDano(10.f); 
                balaColidiu = true;
                break; 
            }
            ++itI;
        }
        if (balaColidiu) {
            itP = projeteis.erase(itP);
        } else {
            ++itP;
        }
    }

    // COLISÃO: Bala do Inimigo acerta a Base ou o Herói (o heroi é imortal)
    auto itPI = projeteisInimigos.begin();
    while (itPI != projeteisInimigos.end()) {
        bool balaDestruida = false;

        if (itPI->getBounds().findIntersection(base.getBounds()).has_value()) {
            base.tomarDano(5.f); 
            balaDestruida = true;
        } 
        else if (itPI->getBounds().findIntersection(heroi.getBounds()).has_value()) {
            balaDestruida = true;
        }

        if (balaDestruida) {
            itPI = projeteisInimigos.erase(itPI);
        } else {
            ++itPI;
        }
    }

    // COLISÃO: Inimigo bate fisicamente na Base ou morre por dano
    auto itInim = inimigos.begin();
    while (itInim != inimigos.end()) {
        if (itInim->getBounds().findIntersection(base.getBounds()).has_value()) {
            base.tomarDano(10.f);             
            itInim = inimigos.erase(itInim);  
        } else if (itInim->estaMorto()) {
            sf::Vector2f posMorte = itInim->getPosicao();
            int sorteio = std::rand() % 100;
            if (sorteio < 70) {
                itens.push_back(Item(posMorte, TipoItem::Municao));
            } else {
                itens.push_back(Item(posMorte, TipoItem::Vida));
            }
            itInim = inimigos.erase(itInim);
        } else {
            ++itInim;
        }
    }

    // COLISÃO: Herói coleta item do chão 
    auto itIte = itens.begin();
    while (itIte != itens.end()) {
        if (heroi.getBounds().findIntersection(itIte->getBounds()).has_value()) {
            if (itIte->getTipo() == TipoItem::Municao) {
                heroi.ganharMunicao(10);
            } else {
                heroi.curar(20);
            }
            itIte = itens.erase(itIte);
        } else {
            ++itIte;
        }
    }

    atualizarHUD();
}

void Jogo::render() {
    window.clear(sf::Color::White); 

    base.render(window);

    for (auto& item : itens) {
        item.render(window);
    }

    for (auto& projetil : projeteis) {
        projetil.render(window);
    }

    for (auto& projetilInim : projeteisInimigos) {
        projetilInim.render(window);
    }

    for (auto& inimigo : inimigos) {
        inimigo.render(window);
    }

    heroi.render(window);
    window.draw(textoHUD);

    if (estadoAtual == EstadoJogo::Pausado) {
        textoMenu.setString(U"JOGO PAUSADO\n[Aperte ESC para voltar]");
        sf::FloatRect boundsTexto = textoMenu.getLocalBounds();
        textoMenu.setOrigin({boundsTexto.size.x / 2.f, boundsTexto.size.y / 2.f});
        textoMenu.setPosition({1280.f / 2.f, 720.f / 2.f});
        textoMenu.setFillColor(sf::Color::Yellow);
        window.draw(textoMenu);
    } 
    else if (estadoAtual == EstadoJogo::GameOver) {
        textoMenu.setString(U"FIM DE JOGO\nA Base foi Destruida!\n\n[Aperte 'R' para Reiniciar]");
        sf::FloatRect boundsTexto = textoMenu.getLocalBounds();
        textoMenu.setOrigin({boundsTexto.size.x / 2.f, boundsTexto.size.y / 2.f});
        textoMenu.setPosition({1280.f / 2.f, 720.f / 2.f});
        textoMenu.setFillColor(sf::Color::Red);
        window.draw(textoMenu);
    }
    else if (estadoAtual == EstadoJogo::Vitoria) {
        textoMenu.setString(U"VITÓRIA!\nVocê defendeu a base por 60s!\n\n[Aperte 'R' para Reiniciar]");
        sf::FloatRect boundsTexto = textoMenu.getLocalBounds();
        textoMenu.setOrigin({boundsTexto.size.x / 2.f, boundsTexto.size.y / 2.f});
        textoMenu.setPosition({1280.f / 2.f, 720.f / 2.f});
        textoMenu.setFillColor(sf::Color::Green);
        window.draw(textoMenu);
    }

    window.display();
}