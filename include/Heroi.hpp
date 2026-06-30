#ifndef HEROI_HPP
#define HEROI_HPP
#include <SFML/Graphics.hpp>

class Heroi {
public:
    float x, y;
    float raio;
    float velocidade;
    int vida;
    int vidaMax;
    int municao;
    float destX, destY;
    bool temDestino;

    Heroi(float px, float py);
    void setDestino(float dx, float dy);
    void atualizar(float dt);
    void desenhar(sf::RenderWindow& janela);
    bool podeAtirar();
    void gastaMunicao();
    void pegaMunicao(int q);
    void tomaDano(int dano);
    bool vivo();
};
#endif
