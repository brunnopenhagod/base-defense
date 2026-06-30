#ifndef INIMIGO_HPP
#define INIMIGO_HPP
#include <SFML/Graphics.hpp>

class Inimigo {
public:
    float x, y;
    float raio;
    float velocidade;
    int vida;
    int tipo;   // 0 = normal, 1 = rapido, 2 = tanque
    float recarga;
    float timerTiro;
    sf::Color cor;
    bool ativo;

    Inimigo(float px, float py, int t);
    void update(float dt, float alvoX, float alvoY);
    void desenhar(sf::RenderWindow& janela);
    bool podeAtirar();
    void tomaDano(int dano);
    bool vivo();
    int dropMunicao();
};
#endif
