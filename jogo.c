#include "jogo.h"
#include "visual.h"
#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>
#include <time.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

typedef enum {
    MENU,
    JOGANDO,
    PAUSA,
    VITORIA,
    DERROTA,
    DIGITANDO,
    RANQUE
} Estado_Jogo;

Estado_Jogo estado_jogo = MENU;
int pontuacao = 0;
time_t inicio_tempo;
int tempo = 0;

float jogador_x = 0.0f;
float jogador_y = -0.75f;
float bala_x = 0.0f, bala_y;
int estado_bala = 0;
int invencivel = 0;
time_t inicio_invencivel = 0;

#define LINHAS 3
#define COLUNAS 5

float inimigos[LINHAS][COLUNAS][2];
int inimigos_vivos[LINHAS][COLUNAS];

float passos_inimigo = 0.002f;
int pontos_linhas[LINHAS] = {400, 300, 200};

float bala_diag_x[2];
float bala_diag_y[2];
float bala_diag_dx[2];
float bala_diag_dy[2];
int bala_diag_ativa[2] = {0, 0};

float bala_inimigo_x = 0.0f;
float bala_inimigo_y = 0.0f;
int bala_inimigo_ativa = 0;

float barreira_x[COLUNAS];
float barreira_y[COLUNAS];
int barreira_ativa[COLUNAS] = {0};

time_t ultimo_tiro_inimigo = 0;

float explosao_x = 0.0f;
float explosao_y = 0.0f;
float explosao_raio = 0.0f;
int explosao_ativa = 0;

char nome_jogador[20] = "";
int contador_nome = 0;

typedef struct {
    char nome[20];
    int pontos;
} Pontuacao;

Pontuacao ranqueamento[10];
int numero_pontuacoes = 0;

int largura_imagem = 800;
int altura_imagem = 600;
int contador_imagem = 0;

float animacao_fogo = 0.0f;

int estado_tremor = 0;
int tempo_tremor = 0;
int derrota_pendente = 0;

void salvar_pontuacao() {
    FILE *f = fopen("ranqueamento.txt", "a");
    if (f != NULL) {
        fprintf(f, "%s %d\n", nome_jogador, pontuacao);
        fclose(f);
    }
}

int comparar(const void *a, const void *b) {
    return ((Pontuacao*)b)->pontos - ((Pontuacao*)a)->pontos;
}

void carregar_ranque() {
    FILE *f = fopen("ranqueamento.txt", "r");
    numero_pontuacoes = 0;

    if (f != NULL) {
        while (fscanf(f, "%s %d", ranqueamento[numero_pontuacoes].nome, &ranqueamento[numero_pontuacoes].pontos) != EOF) {
            numero_pontuacoes++;
        }
        fclose(f);
    }

    qsort(ranqueamento, numero_pontuacoes, sizeof(Pontuacao), comparar);
}

void resetar_inimigos() {
    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            inimigos[i][j][0] = -0.2f + j * 0.25f;
            inimigos[i][j][1] = 0.7f - i * 0.2f;
            inimigos_vivos[i][j] = 1;
        }
    }

}

void reiniciar_jogo() {
    pontuacao = 0;
    tempo = 0;
    estado_bala = 0;
    jogador_x = 0.0f;
    resetar_inimigos();
    inicio_tempo = time(NULL);
    srand(time(NULL));
    bala_inimigo_ativa = 0;
    bala_diag_ativa[0] = 0;
    bala_diag_ativa[1] = 0;
    for (int j = 0; j < COLUNAS; j++) {
        barreira_ativa[j] = 0;
    }
    ultimo_tiro_inimigo = time(NULL);
}

void tela() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    char buffer[50];

    if (estado_jogo == MENU) {
        glColor3f(1,1,0);
        desenhar_texto("SPACE INVADERS", -0.2f, 0.2f);
        glColor3f(1,1,1);
        desenhar_texto("Clique para Comecar", -0.2f, 0.0f);
    } 
    else if (estado_jogo == PAUSA) {
        glColor3f(1,1,0);
        desenhar_texto("JOGO PAUSADO", -0.2f, 0.2f);
        desenhar_texto("Pressione 'P' para continuar", -0.35f, 0.0f);

        glColor3f(1,1,1);
        sprintf(buffer, "Pontuacao: %d  Tempo: %ds", pontuacao, tempo);
        desenhar_texto(buffer, -0.9f, 0.9f);
    }
    else if (estado_jogo == VITORIA) {
        glColor3f(0,1,0);
        desenhar_texto_centro("VOCE VENCEU!", 0.3f);

        glColor3f(1,1,1);
        sprintf(buffer, "PONTUACAO FINAL: %d", pontuacao);
         desenhar_texto_centro(buffer, 0.1f);

        glColor3f(1,1,0);
        desenhar_texto_centro("Pressione 'R' para Reiniciar", -0.1f);
        desenhar_texto_centro("Pressione 'O' para salvar no ranqueamento", -0.2f);
    }
    else if (estado_jogo == DERROTA) {
        glColor3f(1,0,0);
        desenhar_texto_centro("FIM DE JOGO!", 0.3f);

        glColor3f(1,1,1);
        sprintf(buffer, "PONTUACAO FINAL: %d", pontuacao);
         desenhar_texto_centro(buffer, 0.1f);

        glColor3f(1,1,0);
        desenhar_texto_centro("Pressione 'R' para Reiniciar", -0.1f);
        desenhar_texto_centro("Pressione 'O' para salvar no ranqueamento", -0.2f);
    }
    else if (estado_jogo == DIGITANDO) {
    glColor3f(1,1,1);
    desenhar_texto("Digite seu nome:", -0.2f, 0.2f);

    desenhar_texto(nome_jogador, -0.1f, 0.0f);
    }
    else if (estado_jogo == RANQUE) {

    glColor3f(1,1,0);
    desenhar_texto("Ranking", -0.1f, 0.7f);

    char buffer[50];

    for (int i = 0; i < numero_pontuacoes && i < 10; i++) {
        glColor3f(1, 1, 1);
        sprintf(buffer, "%d. %s - %d", i+1, ranqueamento[i].nome, ranqueamento[i].pontos);
        desenhar_texto(buffer, -0.3f, 0.5f - i * 0.1f);
    }

    glColor3f(1,1,0);
    desenhar_texto("Pressione R para Reiniciar", -0.3f, -0.8f);
    }
    else {

        if (estado_tremor) {
            float tremor_x = ((rand() % 10) - 5) / 300.0f;
            float tremor_y = ((rand() % 10) - 5) / 300.0f;

            glTranslatef(tremor_x, tremor_y, 0);
        }

        desenha_nave(jogador_x, jogador_y);
        if (estado_bala) {
            glColor3f(1,1,0);
            glRectf(bala_x - 0.01f, bala_y, bala_x + 0.01f, bala_y + 0.05f);
        }

        for (int k = 0; k < 2; k++) {
            if (bala_diag_ativa[k]) {
                glColor3f(0, 0.5, 0);
                glRectf(bala_diag_x[k] - 0.01f, bala_diag_y[k],
                        bala_diag_x[k] + 0.01f, bala_diag_y[k] - 0.05f);
            }
        }

        if (bala_inimigo_ativa) {
            glColor3f(0.5, 0, 0);
            glRectf(bala_inimigo_x - 0.01f, bala_inimigo_y,
                    bala_inimigo_x + 0.01f, bala_inimigo_y - 0.05f);
        }

        for (int i = 0; i < LINHAS; i++) {
            for (int j = 0; j < COLUNAS; j++) {
                if (inimigos_vivos[i][j]) {
                    desenha_inimigo(inimigos[i][j][0], inimigos[i][j][1], i);
                }
            }
        }

        for (int j = 0; j < COLUNAS; j++) {
            if (barreira_ativa[j]) {
                desenha_barreira(barreira_x[j], barreira_y[j] - 0.1f);
            }
        }       

        if (explosao_ativa) {
            desenha_explosao(explosao_x, explosao_y, explosao_raio);
        }

        glColor3f(1,1,1);
        sprintf(buffer, "Pontuacao: %d  Tempo: %ds", pontuacao, tempo);
        desenhar_texto(buffer, -0.9f, 0.9f);
        desenhar_texto("I: Print", 0.7f, 0.9f);
    }

    glutSwapBuffers();
}

void salvar_imagem(const char* nome_arquivo, int largura, int altura) {
    FILE *f = fopen(nome_arquivo, "wb");
    if (!f) return;

    unsigned char *pixels = (unsigned char*) malloc(3 * largura * altura);

    glReadPixels(0, 0, largura, altura, GL_RGB, GL_UNSIGNED_BYTE, pixels);

    fprintf(f, "P6\n%d %d\n255\n", largura, altura);

    for (int y = altura - 1; y >= 0; y--) {
        fwrite(pixels + y * largura * 3, 3, largura, f);
    }

    fclose(f);
    free(pixels);
}

void teclado(unsigned char tecla, int x, int y) {
    if (estado_jogo == DIGITANDO) {
        if (tecla == 13) { 
            nome_jogador[contador_nome] = '\0'; 
            salvar_pontuacao(); 
            carregar_ranque(); 
            contador_nome = 0; nome_jogador[0] = '\0'; 
            estado_jogo = RANQUE; 
            return; 
        }
        if (tecla == 8 && contador_nome > 0) { 
            contador_nome--; 
            nome_jogador[contador_nome] = '\0'; 
            return; 
        }
        if (contador_nome < 19 && tecla >= 32 && tecla <= 126) { 
            nome_jogador[contador_nome++] = tecla; 
            nome_jogador[contador_nome] = '\0'; 
        } 
        
        return; 
    }

    if (estado_jogo == VITORIA || estado_jogo == DERROTA) {

        if (tecla == 'o' || tecla == 'O') {
            estado_jogo = DIGITANDO;
            return;
        }

        if (tecla == 'r' || tecla == 'R') {
            estado_jogo = MENU;
            return;
}

        return;
    }

    if (estado_jogo == RANQUE) {
        if (tecla == 'r' || tecla == 'R') {
            estado_jogo = MENU;
            return;
}

        return;
    }
    
    switch (tecla) {

        case 'i':
        case 'I':
            if (estado_jogo == JOGANDO) {
                char nomeArquivo[50];
                sprintf(nomeArquivo, "print_%d.ppm", contador_imagem++);
                salvar_imagem(nomeArquivo, largura_imagem, altura_imagem);
            }
            break;
        case 'p':
        case 'P':
            if (estado_jogo == JOGANDO) estado_jogo = PAUSA;
            else if (estado_jogo == PAUSA) estado_jogo = JOGANDO;
            break;
        case 'a':
            jogador_x -= 0.08f;
            if (jogador_x < -0.9f) 
                jogador_x = -0.9f;
            break;

        case 'd':
            jogador_x += 0.08f;
            if (jogador_x > 0.9f) 
                jogador_x = 0.9f;
            break;
        case 27: exit(0);
    }
}

void mouse(int botao, int estado, int x, int y) {
    if (botao == GLUT_LEFT_BUTTON && estado == GLUT_DOWN) {

        if (estado_jogo == MENU) {
            reiniciar_jogo();
            estado_jogo = JOGANDO;
            return;
        }

        if (!estado_bala && estado_jogo == JOGANDO) {
            estado_bala = 1;
            bala_x = jogador_x;
            bala_y = jogador_y;
            som_tiro();
        }
    }
}

void atualizacao(int valor) {
    if (estado_jogo == JOGANDO) {
        animacao_fogo += 0.1f;

        time_t agora = time(NULL);
        tempo = (int)(agora - inicio_tempo);

        int mudar = 0;

        if (tempo_tremor > 0) {
            tempo_tremor--;

            if (tempo_tremor <= 0) {
                estado_tremor = 0;

                if (derrota_pendente) {
                    estado_jogo = DERROTA;
                    derrota_pendente = 0;
                }
            }
        }

        if (invencivel) {
            if (difftime(time(NULL), inicio_invencivel) >= 5.0) {
                invencivel = 0;
            }
        }
    
        for (int k = 0; k < 2; k++) {
            if (bala_diag_ativa[k]) {
                bala_diag_x[k] += bala_diag_dx[k];
                bala_diag_y[k] += bala_diag_dy[k];

                if (!invencivel &&
                    bala_diag_y[k] < jogador_y + 0.05f &&
                    bala_diag_x[k] > jogador_x - 0.05f &&
                    bala_diag_x[k] < jogador_x + 0.05f) {

                    estado_tremor = 1;
                    tempo_tremor = 60;
                    derrota_pendente = 1;
                }

                if (bala_diag_y[k] < -1.0f ||
                    bala_diag_x[k] < -1.0f ||
                    bala_diag_x[k] > 1.0f) {

                    bala_diag_ativa[k] = 0;
                }
            }
        }
    
        if (difftime(agora, ultimo_tiro_inimigo) >= 1) {

            ultimo_tiro_inimigo = agora;

            int chance = rand() % 100;

            if (chance < 75) {

                if (!bala_inimigo_ativa) {
                    int vivos[COLUNAS];
                    int count = 0;

                    for (int j = 0; j < COLUNAS; j++) {
                        if (inimigos_vivos[1][j]) {
                            vivos[count++] = j;
                        }
                    }

                    if (count > 0) {
                        int j = vivos[rand() % count];

                        bala_inimigo_x = inimigos[1][j][0];
                        bala_inimigo_y = inimigos[1][j][1];
                        bala_inimigo_ativa = 1;
                    }
                }


                if (!bala_diag_ativa[0] && !bala_diag_ativa[1]) {

                    int vivos[COLUNAS];
                    int count = 0;

                    for (int j = 0; j < COLUNAS; j++) {
                        if (inimigos_vivos[0][j]) {
                            vivos[count++] = j;
                        }
                    }

                    if (count > 0) {
                        int j = vivos[rand() % count];

                        float origem_x = inimigos[0][j][0];
                        float origem_y = inimigos[0][j][1];

                        bala_diag_x[0] = origem_x;
                        bala_diag_y[0] = origem_y;
                        bala_diag_dx[0] = -0.01f;
                        bala_diag_dy[0] = -0.02f;
                        bala_diag_ativa[0] = 1;
 
                        bala_diag_x[1] = origem_x;
                        bala_diag_y[1] = origem_y;
                        bala_diag_dx[1] = 0.01f;
                        bala_diag_dy[1] = -0.02f;
                        bala_diag_ativa[1] = 1;
                    }
                }
                
                int vivos[COLUNAS];
                int count = 0;
                for (int j = 0; j < COLUNAS; j++) {
                    if (inimigos_vivos[2][j] && !barreira_ativa[j]) {
                        vivos[count++] = j;
                    }
                }
                if (count > 0) {
                chance = rand() % 100;
                    if (chance < 33) { 
                        int posicao_barreira = vivos[rand() % count];
                        if (inimigos_vivos[2][posicao_barreira] && !barreira_ativa[posicao_barreira]) {
                            barreira_x[posicao_barreira] = inimigos[2][posicao_barreira][0];
                            barreira_y[posicao_barreira] = inimigos[2][posicao_barreira][1] - 0.1f;
                            barreira_ativa[posicao_barreira] = 1;                        
                        }   
                    }
                }         
            }
        }

        if (bala_inimigo_ativa) {
            bala_inimigo_y -= 0.03f;

            if (!invencivel &&
                bala_inimigo_y < jogador_y + 0.05f &&
                bala_inimigo_x > jogador_x - 0.05f &&
                bala_inimigo_x < jogador_x + 0.05f) {

                estado_tremor = 1;
                tempo_tremor = 60;
                derrota_pendente = 1;
            }

            if (bala_inimigo_y < -1.0f) {
                bala_inimigo_ativa = 0;
            }
        }

        for (int i = 0; i < LINHAS; i++) {
            for (int j = 0; j < COLUNAS; j++) {
                if (inimigos_vivos[i][j]) {
                    inimigos[i][j][0] += passos_inimigo;

                    if (i == 2 && barreira_ativa[j]) {
                        barreira_x[j] = inimigos[i][j][0];
                        barreira_y[j] = inimigos[i][j][1] - 0.1f;
                    }

                    if (inimigos[i][j][0] > 0.9f || inimigos[i][j][0] < -0.9f) {
                        mudar = 1;
                    }
                }
            }
        }


        if (mudar) {
            passos_inimigo *= -1;

            for (int i = 0; i < LINHAS; i++) {
                for (int j = 0; j < COLUNAS; j++) {
                    inimigos[i][j][1] -= 0.05f;
                }
            }
        }

        if (estado_bala) {
            bala_y += 0.05f;

            for (int j = 0; j < COLUNAS; j++) {
                if (barreira_ativa[j]) {

                    if (bala_y > barreira_y[j] - 0.05f &&
                        bala_y < barreira_y[j] &&
                        bala_x > barreira_x[j] - 0.08f &&
                        bala_x < barreira_x[j] + 0.08f) {

                        barreira_ativa[j] = 0;
                        estado_bala = 0;
                        break;
                    }
                }
            }

            for (int i = 0; i < LINHAS; i++) {
                for (int j = 0; j < COLUNAS; j++) {

                    if (inimigos_vivos[i][j]) {
                        float inimigo_x = inimigos[i][j][0];
                        float inimigo_y = inimigos[i][j][1];

                        if (bala_y > inimigo_y - 0.05f &&
                            bala_y < inimigo_y + 0.05f &&
                            bala_x > inimigo_x - 0.05f &&
                            bala_x < inimigo_x + 0.05f) {

                            inimigos_vivos[i][j] = 0;
                            som_morte(); 
                                
                            explosao_x = inimigo_x;
                            explosao_y = inimigo_y;
                            explosao_raio = 0.02f;
                            explosao_ativa = 1;
                                
                            pontuacao += pontos_linhas[i] - tempo;
                            if (i == 1) {
                                int chance = rand() % 100;
                                if (chance < 33) {
                                    invencivel = 1;
                                    inicio_invencivel = time(NULL);
                                }
                            }
                            estado_bala = 0;
                            break;
                        }
                    }
                }
            }

            if (bala_y > 1.0f) 
                estado_bala = 0;
        }

        if (explosao_ativa) {
            explosao_raio += 0.006f;

            if (explosao_raio > 0.1f) {
                explosao_ativa = 0;
            }
        }

        for (int i = 0; i < LINHAS; i++) {
            for (int j = 0; j < COLUNAS; j++) {
                if (inimigos_vivos[i][j] && inimigos[i][j][1] < jogador_y + 0.05f) {
                    
                    estado_tremor = 1;
                    tempo_tremor = 60;
                    derrota_pendente = 1;
                }
            }
        }


        int algum_vivo = 0;
        for (int i = 0; i < LINHAS && !algum_vivo; i++) {
            for (int j = 0; j < COLUNAS; j++) {
                if (inimigos_vivos[i][j]) {
                    algum_vivo = 1;
                    break;
                }
            }
        }

        if (!algum_vivo) {
            estado_jogo = VITORIA;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, atualizacao, 0);
}