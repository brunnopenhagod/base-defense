#ifndef PROJETIL_HPP
#define PROJETIL_HPP
#include <SFML/Graphics.hpp>

class Projetil {
public:
    float x, y;
    float raio;
    float dirX, dirY;
    float origX, origY;
    float alcance;
    float velocidade;
    int dono;   // 0 = heroi, 1 = inimigo
    int dano;
    bool ativo;

    Projetil(float px, float py, float alvoX, float alvoY, int d);
    void update(float dt);
    void desenhar(sf::RenderWindow& janela);
};
#endif
