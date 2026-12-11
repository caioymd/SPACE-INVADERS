#ifndef VISUAL_H
#define VISUAL_H

void desenha_nave(float x, float y);
void desenha_barreira(float x, float y);
void desenha_inimigo(float x, float y, int linha);
void desenhar_texto(const char* texto, float x, float y);
void desenhar_texto_centro(const char* texto, float y);
void desenha_explosao(float x, float y, float raio);
void som_tiro();
void som_morte();
#endif