#include <GL/glut.h>
#include <math.h>
#include <string.h>
#include "visual.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

extern float jogador_x, jogador_y;
extern float bala_x, bala_y;
extern int estado_bala;
extern int tempo;
extern int pontuacao;
extern int largura, altura;
extern int estado_jogo;

extern float inimigos[3][6][2];
extern int inimigos_vivos[3][6];

extern int invencivel;
extern float animacao_fogo;


void desenhar_texto_centro(const char* texto, float y) {
    int largura = 0;

    for (int i = 0; texto[i] != '\0'; i++) {
        largura += glutBitmapWidth(GLUT_BITMAP_HELVETICA_18, texto[i]);
    }

    float x = - (largura / 2.0f) / 400.0f;

    glRasterPos2f(x, y);

    for (int i = 0; texto[i] != '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, texto[i]);
    }
}

void desenhar_texto(const char* texto, float x, float y) {
    glRasterPos2f(x, y);
    while (*texto) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *texto++);
}

void som_tiro() {
    Beep(800, 100); 
}

void som_morte() {
    Beep(300, 150);
}

void desenha_nave(float x, float y) {

    float opacidade_nave = 1.0f;

    if (invencivel) {
        opacidade_nave = 0.5f + 0.5f * sin(animacao_fogo);
    }

    glColor4f(1.0f, 1.0f, 1.0f, opacidade_nave);
    glBegin(GL_TRIANGLES);
        glVertex2f(x, y);
        glVertex2f(x - 0.05f, y - 0.1f);
        glVertex2f(x + 0.05f, y - 0.1f);
    glEnd();

    glColor4f(0.7f, 0.7f, 0.7f, opacidade_nave);
    glBegin(GL_QUADS);
        glVertex2f(x - 0.02f, y - 0.1f);
        glVertex2f(x + 0.02f, y - 0.1f);
        glVertex2f(x + 0.02f, y - 0.15f);
        glVertex2f(x - 0.02f, y - 0.15f);
    glEnd();

    glColor4f(0.2f, 0.6f, 1.0f, opacidade_nave);
    glBegin(GL_TRIANGLES);
        glVertex2f(x, y - 0.02f);
        glVertex2f(x - 0.025f, y - 0.07f);
        glVertex2f(x + 0.025f, y - 0.07f);
    glEnd();

    float tamanho_fogo = 0.05f + 0.04f * sin(animacao_fogo);

    glColor4f(1.0f, 0.5f, 0.0f, opacidade_nave);
    glBegin(GL_TRIANGLES);
        glVertex2f(x, y - 0.15f - tamanho_fogo);
        glVertex2f(x - 0.02f, y - 0.15f);
        glVertex2f(x + 0.02f, y - 0.15f);
    glEnd();
}

void desenha_barreira(float x, float y) {

    float largura = 0.08f;
    float altura = 0.10f;

    glColor4f(0.3f, 0.8f, 1.0f, 0.25f);

    glBegin(GL_QUADS);
        glVertex2f(x - largura, y + 0.05f);
        glVertex2f(x + largura, y + 0.05f);
        glVertex2f(x + largura, y + altura);
        glVertex2f(x - largura, y + altura);
    glEnd();
}

void desenhar_imagem(int imagem[5][5], float x, float y, float t) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (imagem[i][j]) {
                glRectf(
                    x + (j-2)*t,
                    y + (2-i)*t,
                    x + (j-2)*t + t,
                    y + (2-i)*t + t
                );
            }
        }
    }
}

void desenha_inimigo(float x, float y, int linha) {

    float t = 0.02f;
    int frame = (tempo % 2);

    int imagem1[5][5];
    int imagem2[5][5];

    if (linha == 0) {
        glColor3f(0.0f, 1.0f, 0.0f);

        int s1[5][5] = {
            {0,1,0,1,0},
            {1,1,1,1,1},
            {1,0,1,0,1},
            {1,1,1,1,1},
            {0,1,0,1,0}
        };

        int s2[5][5] = {
            {0,1,0,1,0},
            {1,1,1,1,1},
            {1,0,1,0,1},
            {0,1,1,1,0},
            {1,0,0,0,1}
        };

        memcpy(imagem1, s1, sizeof(s1));
        memcpy(imagem2, s2, sizeof(s2));
    }

    else if (linha == 1) {
        glColor3f(1.0f, 0.0f, 0.0f);

        int s1[5][5] = {
            {0,1,0,1,0},
            {1,1,1,1,1},
            {1,0,1,0,1},
            {1,1,1,1,1},
            {1,0,0,0,1}
        };

        int s2[5][5] = {
            {1,0,0,0,1},
            {0,1,1,1,0},
            {1,0,1,0,1},
            {1,1,1,1,1},
            {0,1,0,1,0}
        };

        memcpy(imagem1, s1, sizeof(s1));
        memcpy(imagem2, s2, sizeof(s2));
    }

    else if (linha == 2) {
        glColor3f(0.0f, 0.0f, 1.0f);

        int s1[5][5] = {
            {1,1,0,1,1},
            {1,1,1,1,1},
            {1,0,1,0,1},
            {1,1,1,1,1},
            {0,1,1,1,0}
        };

        int s2[5][5] = {
            {1,0,1,0,1},
            {1,1,1,1,1},
            {1,0,1,0,1},
            {1,1,1,1,1},
            {0,1,0,1,0}
        };

        memcpy(imagem1, s1, sizeof(s1));
        memcpy(imagem2, s2, sizeof(s2));
    }

    int (*imagem)[5] = (frame == 0) ? imagem1 : imagem2;

    desenhar_imagem(imagem, x, y, t);
}

void desenha_explosao(float x, float y, float raio) {
    glColor4f(1.0f, 0.5f, 0.0f, 0.5f);
    float correcao_tela = 800.0f / 600.0f;

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (int ang = 0; ang <= 360; ang += 10) {
        float rad = ang * M_PI / 180.0f;
        glVertex2f(x + cos(rad) * raio/ correcao_tela,
                   y + sin(rad) * raio);
    }
    glEnd();
}
