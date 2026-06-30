#ifndef JOGO_HPP
#define JOGO_HPP
#include <SFML/Graphics.hpp>
#include <string>
#include "Estruturas.hpp"
#include "Heroi.hpp"
#include "Inimigo.hpp"
#include "Projetil.hpp"
#include "Base.hpp"
#include "Municao.hpp"

class Jogo {
public:
    sf::RenderWindow janela;
    int larguraTela;
    int alturaTela;

    Heroi* heroi;
    Base* base;

    ListaInimigo inimigos;
    ListaProjetil projeteis;
    ListaMunicao municoes;
    FilaInt filaSpawn;

    int estado;   // 0 = jogando, 1 = pausado, 2 = vitoria, 3 = derrota

    float timerSpawn;
    float intervaloSpawn;
    float timerOnda;
    float intervaloOnda;
    float tempoTotal;
    float tempoPraVencer;
    int abatidos;

    sf::Font fonte;
    bool temFonte;

    Jogo();
    ~Jogo();
    void rodar();
    void eventos();
    void atualizar(float dt);
    void desenhar();
    void gerarOnda();
    void spawnar();
    void colisoes();
    void limpar();
    void reiniciar();
    void texto(std::string s, float x, float y, int tam, sf::Color cor);
};
#endif
