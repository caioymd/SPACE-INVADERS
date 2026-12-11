#include <GL/glut.h>
#include "jogo.h"

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Space Invaders");

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glutDisplayFunc(tela);
    glutKeyboardFunc(teclado);
    glutMouseFunc(mouse);
    glutTimerFunc(16, atualizacao, 0);

    glutMainLoop();
    return 0;
}