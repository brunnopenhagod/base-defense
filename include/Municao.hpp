#ifndef MUNICAO_HPP
#define MUNICAO_HPP
#include <SFML/Graphics.hpp>

class Municao {
public:
    float x, y;
    int qtd;
    float raio;
    float tempoVida;
    bool ativo;

    Municao(float px, float py, int q);
    void update(float dt);
    void desenhar(sf::RenderWindow& janela);
};
#endif
