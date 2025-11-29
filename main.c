#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NOME 30
#define MAX_JOGADORES_PARTIDA 10
#define HP_INICIAL 100

typedef struct {
    char nome[MAX_NOME];
    int hp;
    int ataque; // dano máximo que o jogador pode causar
} Jogador;

typedef struct No {
    Jogador j;
    struct No *prox;
} No;

/* -------- FILA DE ESPERA (QUEUE) -------- */
typedef struct {
    No *ini;
    No *fim;
} Fila;

void inicializarFila(Fila *f) {
    f->ini = NULL;
    f->fim = NULL;
}

int filaVazia(Fila *f) {
    return (f->ini == NULL);
}

void enfileirar(Fila *f, Jogador j) {
    No *novo = (No *) malloc(sizeof(No));
    if (!novo) {
        printf("Erro de memoria ao enfileirar.\n");
        return;
    }
    novo->j = j;
    novo->prox = NULL;

    if (filaVazia(f)) {
        f->ini = novo;
        f->fim = novo;
    } else {
        f->fim->prox = novo;
        f->fim = novo;
    }
}

int desenfileirar(Fila *f, Jogador *j) {
    if (filaVazia(f)) {
        return 0;
    }
    No *aux = f->ini;
    *j = aux->j;
    f->ini = aux->prox;
    if (f->ini == NULL) {
        f->fim = NULL;
    }
    free(aux);
    return 1;
}

void mostrarFila(Fila *f) {
    No *atual = f->ini;
    printf("\n--- FILA DE ESPERA ---\n");
    if (!atual) {
        printf("Nenhum jogador na fila.\n");
        return;
    }
    while (atual) {
        printf("Jogador: %-20s | HP: %3d | Ataque: %2d\n",
               atual->j.nome, atual->j.hp, atual->j.ataque);
        atual = atual->prox;
    }
}

/* -------- LISTA LIGADA DA PARTIDA -------- */

int contarJogadores(No *lista) {
    int c = 0;
    No *atual = lista;
    while (atual) {
        c++;
        atual = atual->prox;
    }
    return c;
}

void inserirJogadorPartida(No **lista, Jogador j) {
    No *novo = (No *) malloc(sizeof(No));
    if (!novo) {
        printf("Erro de memoria ao inserir jogador na partida.\n");
        return;
    }
    novo->j = j;
    novo->prox = NULL;

    if (*lista == NULL) {
        *lista = novo;
    } else {
        No *atual = *lista;
        while (atual->prox) {
            atual = atual->prox;
        }
        atual->prox = novo;
    }
}

void mostrarPartida(No *lista) {
    printf("\n=== JOGADORES NA PARTIDA ===\n");
    if (lista == NULL) {
        printf("Nenhum jogador em partida.\n");
        return;
    }
    No *atual = lista;
    while (atual) {
        printf("Jogador: %-20s | HP: %3d | Ataque: %2d\n",
               atual->j.nome, atual->j.hp, atual->j.ataque);
        atual = atual->prox;
    }
}

/* Remove jogador pelo ponteiro anterior e atual */
void removerNo(No **lista, No *anterior, No *alvo) {
    if (anterior == NULL) {
        *lista = alvo->prox;
    } else {
        anterior->prox = alvo->prox;
    }
    free(alvo);
}

/* Retorna ponteiro para o jogador na posicao (1..n) */
No* obterPorPosicao(No *lista, int pos) {
    int i = 1;
    No *atual = lista;
    while (atual && i < pos) {
        atual = atual->prox;
        i++;
    }
    return atual;
}

/* Simula uma rodada de combate aleatoria */
void rodadaCombate(No **lista) {
    int qtd = contarJogadores(*lista);
    if (qtd < 2) {
        printf("\nNao ha jogadores suficientes para combate.\n");
        return;
    }

    int p1, p2;
    do {
        p1 = (rand() % qtd) + 1;
        p2 = (rand() % qtd) + 1;
    } while (p1 == p2);

    No *jog1 = obterPorPosicao(*lista, p1);
    No *jog2 = obterPorPosicao(*lista, p2);

    if (!jog1 || !jog2) {
        printf("Erro ao selecionar jogadores para combate.\n");
        return;
    }

    int dano1 = (rand() % jog1->j.ataque) + 1;
    int dano2 = (rand() % jog2->j.ataque) + 1;

    printf("\n*** RODADA DE COMBATE ***\n");
    printf("%s atira em %s causando %d de dano!\n",
           jog1->j.nome, jog2->j.nome, dano1);
    printf("%s atira em %s causando %d de dano!\n",
           jog2->j.nome, jog1->j.nome, dano2);

    jog1->j.hp -= dano2;
    jog2->j.hp -= dano1;

    /* verificar eliminados */
    No *anterior = NULL;
    No *atual = *lista;
    while (atual) {
        No *prox = atual->prox;
        if (atual->j.hp <= 0) {
            printf(">>> %s foi ELIMINADO(a)!\n", atual->j.nome);
            removerNo(lista, anterior, atual);
        } else {
            anterior = atual;
        }
        atual = prox;
    }

    int restantes = contarJogadores(*lista);
    if (restantes == 1) {
        No *vencedor = *lista;
        printf("\n========================================\n");
        printf(" VENCEDOR DA PARTIDA: %s (HP %d)\n",
               vencedor->j.nome, vencedor->j.hp);
        printf("========================================\n");
    } else {
        printf("\nJogadores restantes na partida: %d\n", restantes);
    }
}

/* -------- MENU E FUNÇÕES AUXILIARES -------- */

Jogador criarJogador() {
    Jogador j;
    printf("\nDigite o nome do jogador: ");
    fflush(stdin);
    fgets(j.nome, MAX_NOME, stdin);
    j.nome[strcspn(j.nome, "\n")] = '\0'; // remove \n

    j.hp = HP_INICIAL;
    j.ataque = (rand() % 30) + 10; // ataque entre 10 e 39

    printf("Jogador %s criado com HP %d e ataque maximo %d.\n",
           j.nome, j.hp, j.ataque);

    return j;
}

void moverDaFilaParaPartida(Fila *f, No **partida) {
    int qtdAtual = contarJogadores(*partida);
    while (!filaVazia(f) && qtdAtual < MAX_JOGADORES_PARTIDA) {
        Jogador j;
        if (desenfileirar(f, &j)) {
            inserirJogadorPartida(partida, j);
            printf("Jogador %s entrou na partida.\n", j.nome);
            qtdAtual++;
        }
    }

    if (qtdAtual == 0) {
        printf("\nNenhum jogador em partida. Adicione jogadores na fila.\n");
    } else {
        printf("\nTotal de jogadores na partida: %d\n", qtdAtual);
    }
}

int main() {
    Fila fila;
    No *partida = NULL;
    int opcao;

    srand((unsigned int) time(NULL));
    inicializarFila(&fila);

    do {
        printf("\n========================================\n");
        printf("      DESAFIO FREE FIRE - TEMA 2\n");
        printf("        GERENCIADOR DE PARTIDA\n");
        printf("========================================\n");
        printf("1 - Cadastrar jogador na fila de espera\n");
        printf("2 - Mostrar fila de espera\n");
        printf("3 - Iniciar partida (mover da fila para partida)\n");
        printf("4 - Mostrar jogadores em partida\n");
        printf("5 - Simular rodada de combate\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);
        getchar(); // consumir enter

        switch (opcao) {
            case 1: {
                Jogador j = criarJogador();
                enfileirar(&fila, j);
                break;
            }
            case 2:
                mostrarFila(&fila);
                break;
            case 3:
                moverDaFilaParaPartida(&fila, &partida);
                break;
            case 4:
                mostrarPartida(partida);
                break;
            case 5:
                rodadaCombate(&partida);
                break;
            case 0:
                printf("Encerrando programa...\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }

    } while (opcao != 0);

    /* liberar memoria da fila */
    Jogador lixo;
    while (desenfileirar(&fila, &lixo));

    /* liberar lista da partida */
    No *atual = partida;
    while (atual) {
        No *prox = atual->prox;
        free(atual);
        atual = prox;
    }

    return 0;
}
