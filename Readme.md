## 1. Descrição Geral do Jogo

 Este projeto consiste em um jogo 2D de sobrevivência e defesa. O jogador controla um soldado defensor (esfera rosa) que se movimenta livremente pelo mapa (fundo branco) com o objetivo de proteger uma Base contra ondas de inimigos (esferas vermelhas) que vão em direção ao jogador e tentam destruir sua Base, tendo vitória por tempo (60 segundos) ou derrota, caso a base seja destruída, também tem pausa e reinício, caso ganhe ou perca
 
 ## 2. Recursos Implementados (peguei essa parte escrita do docs do professor, apenas alterando uma coisa ou outra no texto)

1. O herói tem vida limitada a 100
2. O herói tem uma quantidade limitada de projéteis
3. O herói pode se mover em qualquer direção controlado pelo clique do mouse em um local “destino”. Quando se clicar com o botão direito do mouse em um ponto do mapa, o herói tem esse local setado como “destino” e deve caminhar nessa direção.
4. O herói pode sair livremente da base.
5. O herói pode disparar projéteis pressionando a tecla “Q”. O projétil tem um alcance máximo e direção apontando para o cursor do mouse no momento do disparo.
6. Os inimigos surgem nas bordas do mapa aleatoriamente em um intervalo fixo de tempo
7. O inimigo caminha em direção ao herói
8. O inimigo dispara os projéteis sempre em direção ao herói.
9. Os projéteis podem colidir com o herói, outro inimigo, ou com a base.
10. A base deve resistir até um número limitado de tiros, sem regeneração
11. Quando abatido, o inimigo deixa no mapa uma quantidade limitada de projéteis que pode ser coletada pelo herói se o mesmo passar sobre o item ou esse item desaparece após um determinado tempo caso o herói não o colete.
12. O jogo finaliza se a base conseguir ser protegida por um determinado período de tempo ou se ela for destruída.

### Recursos Extras Implementados

sistema de pause com a tecla "esc"
reinício caso perca ou ganhe


##  Conceitos de Computação e Boas Práticas Utilizados

projeto separado em vários arquivos:

* `main.cpp`: Ponto de entrada do sistema. 
* `jogo.h` / `jogo.cpp`: Controlador central do loop principal, eventos, renders e colisões. 
* `heroi.h` / `heroi.cpp`: Encapsula os atributos, vida, munição e movimentação do jogador. 
* `base.h` / `base.cpp`: Gerencia a vida e o comportamento geométrico da base. 
* `inimigo.h` / `inimigo.cpp`: Controla a """IA"""(atirar diretamente no jogador e andar em direção a ele), cooldowns de tiro e atributos dos inimigos. 
* `projetil.h` / `projetil.cpp`: Classe genérica reutilizada tanto para os tiros do herói quanto dos inimigos. 
* `item.h` / `item.cpp`: Trata do comportamento, cronômetro de expiração e tipo de drop (munição/vida). * **Uso Intensivo de Listas Encadeadas (`std::list`):** Para cumprir os requisitos de estruturas de dados e otimização de memória RAM, todas as coleções do jogo que mudam de tamanho de forma volátil usam listas encadeadas. São elas: `projeteis`, `projeteisInimigos`, `inimigos` e `itens`. O gerenciamento de remoção usa iteradores seguros eliminando qualquer risco de vazamento de memória (*memory leaks*). * **Conceitos Sólidos de Orientação a Objetos (OOP):** Emprego rigoroso de encapsulamento (`private`), construtores polimórficos de reinicialização, métodos modificadores e métodos de acesso definidos como constantes (`const`) para blindagem de dados.
## 4. Instruções de Compilação e Execução

### Dependências 

O projeto foi desenvolvido em **C++20** utilizando as dependências nativas do **SFML 3.0** em ambiente Linux (Arch Linux / CachyOS). Garanta que os pacotes do compilador e da biblioteca gráfica estão instalados:  sudo pacman -S gcc sfml
no caso, utilizei distro arch, mas caso use outra distro, use: sudo apt update sudo apt install g++ libsfml-dev OU sudo dnf install gcc-c++ SFML-devel

para COMPILAR o jogo:
rm -f jogo && g++ -std=c++20 main.cpp jogo.cpp heroi.cpp base.cpp projetil.cpp inimigo.cpp item.cpp -o jogo -lsfml-graphics -lsfml-window -lsfml-system

depois: ./jogo