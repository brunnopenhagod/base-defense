#include "Base.hpp"

Base::Base(float px, float py, float l, float a){
    x = px;
    y = py;
    largura = l;
    altura = a;
    estrutura = 100;
    estruturaMax = 100;
    timerRegen = 0;
}

void Base::update(float dt){
    timerRegen = timerRegen + dt;
    if(timerRegen >= 1.0 && estrutura < estruturaMax){
        estrutura = estrutura + 1;
        if(estrutura > estruturaMax) estrutura = estruturaMax;
        timerRegen = 0;
    }
}

void Base::tomaDano(int dano){
    estrutura = estrutura - dano;
    if(estrutura < 0) estrutura = 0;
}

float Base::centroX(){
    return x + largura / 2;
}

float Base::centroY(){
    return y + altura / 2;
}

// faço uma caixa um pouco maior e vejo se o ponto ta dentro dela
bool Base::bateu(float px, float py, float r){
    if(px > x - r && px < x + largura + r && py > y - r && py < y + altura + r){
        return true;
    }
    return false;
}

bool Base::destruida(){
    if(estrutura <= 0) return true;
    return false;
}

void Base::desenhar(sf::RenderWindow& janela){
    sf::RectangleShape ret(sf::Vector2f(largura, altura));
    ret.setPosition({x, y});
    ret.setFillColor(sf::Color(40, 40, 40, 50));
    ret.setOutlineThickness(5);
    float frac = (float)estrutura / estruturaMax;
    int r = 150 + (1 - frac) * 105;
    int g = 40 * frac;
    int b = 20 * frac;
    ret.setOutlineColor(sf::Color(r, g, b));
    janela.draw(ret);
}
