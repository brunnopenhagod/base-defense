#ifndef BASE_HPP
#define BASE_HPP
#include <SFML/Graphics.hpp>

class Base {
public:
    float x, y;
    float largura, altura;
    int estrutura;
    int estruturaMax;
    float timerRegen;

    Base(float px, float py, float l, float a);
    void update(float dt);
    void desenhar(sf::RenderWindow& janela);
    void tomaDano(int dano);
    float centroX();
    float centroY();
    bool bateu(float px, float py, float r);
    bool destruida();
};
#endif
