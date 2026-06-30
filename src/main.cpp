#include <cstdlib>
#include <ctime>
#include "Jogo.hpp"

int main(){
    srand(time(0));
    Jogo jogo;
    jogo.rodar();
    return 0;
}
