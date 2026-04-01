// atividade 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Nó da árvore — representa um funcionário */
typedef struct No {
    int matricula;          /* identificador único (chave de ordenação) */
    char nome[100];
    char cargo[100];
    float salario;
    struct No *left;        /* filho esquerdo: matrícula menor */
    struct No *right;       /* filho direito:  matrícula maior */
} No;

/* Insere um novo funcionário na árvore e retorna a raiz atualizada */
No *inserir(No *raiz, int matricula, char nome[], char cargo[], float salario) {
    /* Posição vazia encontrada: insere aqui */
    if (raiz == NULL) {
        No *novo = (No *) malloc(sizeof(No));
        novo->matricula = matricula;
        strcpy(novo->nome, nome);
        strcpy(novo->cargo, cargo);
        novo->salario = salario;
        novo->left  = NULL;
        novo->right = NULL;
        return novo;
    }

    /* Desce para a esquerda ou direita conforme a matrícula */
    if (matricula < raiz->matricula)
        raiz->left  = inserir(raiz->left,  matricula, nome, cargo, salario);
    else if (matricula > raiz->matricula)
        raiz->right = inserir(raiz->right, matricula, nome, cargo, salario);
    else
        printf("Matricula %d ja cadastrada.\n", matricula);

    return raiz;
}

/* Busca um funcionário pela matrícula; retorna o nó ou NULL */
No *buscar(No *raiz, int matricula) {
    if (raiz == NULL)                return NULL;  /* não encontrado */
    if (matricula == raiz->matricula) return raiz; /* encontrado */

    if (matricula < raiz->matricula)
        return buscar(raiz->left,  matricula);
    else
        return buscar(raiz->right, matricula);
}

/* Atualiza nome, cargo e salário de um funcionário pela matrícula */
void atualizar(No *raiz, int matricula) {
    No *f = buscar(raiz, matricula);

    if (f == NULL) {
        printf("Funcionario nao encontrado.\n");
        return;
    }

    printf("Novo nome  : "); scanf(" %[^\n]", f->nome);
    printf("Novo cargo : "); scanf(" %[^\n]", f->cargo);
    printf("Novo salario: "); scanf("%f", &f->salario);

    printf("Dados atualizados!\n");
}

/* Lista todos os funcionários em ordem crescente de matrícula (in-order) */
void listar(No *raiz) {
    if (raiz == NULL) return;

    listar(raiz->left);  /* visita os menores primeiro */

    printf("Matricula: %d | Nome: %s | Cargo: %s | Salario: R$ %.2f\n",
           raiz->matricula, raiz->nome, raiz->cargo, raiz->salario);

    listar(raiz->right); /* depois os maiores */
}

int main() {
    No *raiz = NULL;
    int opcao, matricula;
    char nome[100], cargo[100];
    float salario;

    do {
        printf("\n1. Inserir\n2. Buscar\n3. Atualizar\n4. Listar\n0. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf("Matricula : "); scanf("%d",      &matricula);
                printf("Nome      : "); scanf(" %[^\n]", nome);
                printf("Cargo     : "); scanf(" %[^\n]", cargo);
                printf("Salario   : "); scanf("%f",      &salario);
                raiz = inserir(raiz, matricula, nome, cargo, salario);
                break;

            case 2:;
                printf("Matricula : "); scanf("%d", &matricula);
                No *f = buscar(raiz, matricula);
                if (f)
                    printf("Nome: %s | Cargo: %s | Salario: R$ %.2f\n",
                           f->nome, f->cargo, f->salario);
                else
                    printf("Funcionario nao encontrado.\n");
                break;

            case 3:
                printf("Matricula : "); scanf("%d", &matricula);
                atualizar(raiz, matricula);
                break;

            case 4:
                if (raiz == NULL) printf("Nenhum funcionario cadastrado.\n");
                else listar(raiz);
                break;
        }

    } while (opcao != 0);

    return 0;
}