
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct timestamp{
    int dia;
    int mes;
    int ano;
    int hora;
    int minuto;
} timestamp;

enum status{
    ATIVO,
    RESOLVIDO
};

enum tipoEvento{
    ACIDENTE_DE_TRANSITO,
    FALHAS_EM_SEMAFOROS,
    INTERRUPCAO_DE_ENERGIA,
    ALAGAMENTOS,
    INCENDIOS
};

void ajusteEntrada(char *str){ // Padroniza a string para MAIUSCULAS para evitar falhas na comparação (ex: "Norte" vs "NORTE")
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = toupper((unsigned char)str[i]);
    }
}
    
typedef struct No{
    int idEvento;
    enum tipoEvento tipo;
    int severidade;
    struct timestamp *registro;
    char regiao[10];
    enum status status;
    int altura;
    struct No *esquerda;
    struct No *direita;
} No;

int altura(No *no){
    if(no == NULL) return 0;
    return no->altura;
}

int maximo(int a, int b){
    return(a>b) ? a:b;
}

int fatorBalanceamento(No *no){
    if (no == NULL) return 0;
    return altura(no->esquerda) - altura(no->direita);    
}

No *criarNo(int idEvento, enum tipoEvento tipo, int severidade, struct timestamp *registro, char *regiao, enum status status){
    No *novo = (No *) malloc(sizeof(No));
    novo->idEvento = idEvento;
    novo->tipo = tipo;
    novo->severidade = severidade;
    novo->registro = registro;
    strncpy(novo->regiao, regiao, 9);
    novo->regiao[9] = '\0';
    novo->status = status;
    novo->esquerda = NULL;
    novo->direita = NULL;
    novo->altura = 1;
    return novo;
}

int totalRotacoes = 0; // Variavel global para contar as rotacoes

No *rotacaoDireita(No *y){
    totalRotacoes++;
    No *x = y->esquerda;
    No *t2 = x->direita;
    
    x->direita = y;
    y->esquerda = t2;
    
    y->altura = 1+maximo(altura(y->esquerda), altura(y->direita));
    x->altura = 1+maximo(altura(x->esquerda), altura(x->direita));
    
    return x;
}

No *rotacaoEsquerda(No *x){
    totalRotacoes++;
    No *y = x->direita;
    No *t2 = y->esquerda;
    
    y->esquerda = x;
    x->direita = t2;
    
    x->altura = 1+maximo(altura(x->esquerda), altura(x->direita));
    y->altura = 1+maximo(altura(y->esquerda), altura(y->direita));
    
    return y;
}

No *balanceamento(No *no){
    no ->altura = 1 + maximo(altura(no->esquerda), altura(no->direita));

    int fb = fatorBalanceamento(no);

    if(fb > 1 && fatorBalanceamento(no->esquerda) >= 0){ //rotação simples esquerda LL
        return rotacaoDireita(no);
    }
    
    if(fb > 1 && fatorBalanceamento(no->esquerda) < 0){ //lr
        no -> esquerda = rotacaoEsquerda(no->esquerda);
        return rotacaoDireita(no);
    }
    
    if(fb < -1 && fatorBalanceamento(no->direita) <= 0){ //rotação simples direita RR
        return rotacaoEsquerda(no);
    }

    if (fb < -1 && fatorBalanceamento(no->direita) > 0) //rl
    {
        no->direita = rotacaoDireita(no->direita);
        return rotacaoEsquerda(no);
    }
    return no;
     
}

No *inserir(No *no, int idEvento, enum tipoEvento tipo, int severidade, struct timestamp *registro, char *regiao, enum status status){
    if (no == NULL)
        return criarNo(idEvento, tipo, severidade, registro, regiao, status);
    
    if (idEvento < no->idEvento)
    {
        no->esquerda = inserir(no->esquerda, idEvento, tipo, severidade, registro, regiao, status);
    }
    else if (idEvento > no->idEvento)
    {
        no->direita = inserir(no->direita, idEvento, tipo, severidade, registro, regiao, status);
    }
    else 
        return no;
    
    return balanceamento(no);
}

No *localizarMenorNo(No *no){
    No *atual = no;
    while (atual->esquerda != NULL)
        atual = atual->esquerda;
    return atual;
}

No *removerNoAVL(No *no, int idEvento) {
    if (no == NULL)
        return no;
    
    if (idEvento < no->idEvento)
        no->esquerda = removerNoAVL(no->esquerda, idEvento);
    else if (idEvento > no->idEvento)
        no->direita = removerNoAVL(no->direita, idEvento);
    else {
        // Encontrou o nó para remover
        if (no->esquerda == NULL || no->direita == NULL) {
            No *temp = no->esquerda ? no->esquerda : no->direita;
            
            if (temp == NULL) { 
                temp = no;
                no = NULL;
            } else { 
                *no = *temp; 
            }
            free(temp);
        } else {
            // Nó com dois filhos: pega o sucessor (menor nó da subárvore direita)
            No *temp = localizarMenorNo(no->direita);
            
            // Copia os dados
            no->idEvento = temp->idEvento;
            no->tipo = temp->tipo;
            no->severidade = temp->severidade;
            no->registro = temp->registro;
            strncpy(no->regiao, temp->regiao, 9);
            no->regiao[9] = '\0';
            no->status = temp->status;
            
            no->direita = removerNoAVL(no->direita, temp->idEvento);
        }
    }
    
    if (no == NULL)
        return no;
        
    return balanceamento(no);
}

No *remover(No *no, int idEvento) {
    // 1. Busca o nó para garantir que ele existe e seja igual a regra de negócio (status) 
    No *atual = no;
    while (atual != NULL && atual->idEvento != idEvento) {
        if (idEvento < atual->idEvento)
            atual = atual->esquerda;
        else
            atual = atual->direita;
    }
    if (atual == NULL) {
        return no;
    }
    
    // 2. Verifica o status
    if (atual->status != RESOLVIDO) {
        printf("Erro: O evento %d nao pode ser removido pois o status nao e RESOLVIDO.\n", idEvento);
        return no; //caso nao de para remover o no 
    }
    
    // 3. Efetua a remoção e rebalanceamento
    return removerNoAVL(no, idEvento);
}

No *buscar(No *no, int idEvento){
    if (no == NULL || no->idEvento == idEvento)
        return no;

    if (idEvento <no->idEvento)
        return buscar(no->esquerda, idEvento);
        
    return buscar(no->direita, idEvento);
}

//  ==============================================================
// metodos de busca
//  ==============================================================

// listagem de eventos ativos por intervalo de severidade
void listarEventosSeveridade(No *no, int min, int max) {
    if (no == NULL) return;
    
    listarEventosSeveridade(no->esquerda, min, max);
    
    if (no->status == ATIVO && no->severidade >= min && no->severidade <= max) {
        printf("ID: %d | Severidade: %d | Regiao: %s | Status: ATIVO\n", no->idEvento, no->severidade, no->regiao);
    }
    
    listarEventosSeveridade(no->direita, min, max);
}

// relatório por regiao
void relatorioPorRegiao(No *no, const char *regiao) {
    if (no == NULL) return;
    
    relatorioPorRegiao(no->esquerda, regiao);
    
    if (no->status == ATIVO && strcmp(no->regiao, regiao) == 0) {
        printf("ID: %d | Severidade: %d | Regiao: %s | Status: ATIVO\n", no->idEvento, no->severidade, no->regiao);
    }
    
    relatorioPorRegiao(no->direita, regiao);
}

// busca por intervalo de ID
void buscaPorIntervaloID(No *no, int minID, int maxID) {
    if (no == NULL) return;
    
    if (no->idEvento > minID) {
        buscaPorIntervaloID(no->esquerda, minID, maxID);
    }
    
    if (no->idEvento >= minID && no->idEvento <= maxID) {
        printf("ID: %d | Severidade: %d | Regiao: %s | Status: %d\n", no->idEvento, no->severidade, no->regiao, no->status);
    }
    
    if (no->idEvento < maxID) {
        buscaPorIntervaloID(no->direita, minID, maxID);
    }
}

//  ==============================================================
// Operacoes de Atualizacao
//  ==============================================================

// Alterar o status de um evento (Ativo -> Resolvido)
void alterarStatus(No *no, int idEvento) {
    No *alvo = buscar(no, idEvento);
    if (alvo != NULL) {
        if (alvo->status == ATIVO) {
            alvo->status = RESOLVIDO;
            printf("Status do evento %d alterado para RESOLVIDO.\n", idEvento);
        } else {
            printf("Erro: O evento %d ja esta RESOLVIDO.\n", idEvento);
        }
    } else {
        printf("Erro: Evento %d nao encontrado.\n", idEvento);
    }
}

// Atualizar severidade de um evento ativo
void atualizarSeveridade(No *no, int idEvento, int novaSeveridade) {
    No *alvo = buscar(no, idEvento);
    if (alvo != NULL) {
        if (alvo->status == ATIVO) {
            alvo->severidade = novaSeveridade;
            printf("Severidade do evento %d atualizada para %d.\n", idEvento, novaSeveridade);
        } else {
            printf("Erro: Nao e possivel atualizar a severidade. O evento %d nao esta ATIVO.\n", idEvento);
        }
    } else {
        printf("Erro: Evento %d nao encontrado.\n", idEvento);
    }
}

//  ==============================================================
// Metricas da Arvore
//  ==============================================================

// 1. Altura total da arvore (ja existe a funcao altura(no), apenas para centralizar)
int alturaTotal(No *no) {
    return altura(no);
}

// 2. Numero total de nos
int contarNos(No *no) {
    if (no == NULL) return 0;
    return 1 + contarNos(no->esquerda) + contarNos(no->direita);
}

// 3. Numero de eventos ativos
int contarEventosAtivos(No *no) {
    if (no == NULL) return 0;
    
    int contagemAtual = (no->status == ATIVO) ? 1 : 0;
    return contagemAtual + contarEventosAtivos(no->esquerda) + contarEventosAtivos(no->direita);
}

// 4. Fator de balanceamento medio da arvore
int somaFatoresBalanceamento(No *no) {
    if (no == NULL) return 0;
    
    int fb = fatorBalanceamento(no);
    
    if (fb < 0) fb = -fb; 
    
    return fb + somaFatoresBalanceamento(no->esquerda) + somaFatoresBalanceamento(no->direita);
}

float fatorBalanceamentoMedio(No *no) {
    int totalNos = contarNos(no);
    if (totalNos == 0) return 0.0;
    
    int somaFB = somaFatoresBalanceamento(no);
    return (float)somaFB / totalNos;
}

// 5. Quantidade total de rotacoes
int getTotalRotacoes() {
    return totalRotacoes;
}

//  ==============================================================
// Menu Interativo
//  ==============================================================


// Funcao para imprimir a arvore
void imprimirArvore(No *raiz, int espaco) {
    if (raiz == NULL) return;
    
    int espacamento = 6;
    espaco += espacamento;
    
    
    imprimirArvore(raiz->direita, espaco);
    
    
    printf("\n");
    for (int i = espacamento; i < espaco; i++) {
        printf(" ");
    }
    printf("%d\n", raiz->idEvento);
    
    
    imprimirArvore(raiz->esquerda, espaco);
}

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void menuCadastros(No **raiz) {
    int opcao;
    do {
        printf("\n--- MENU DE CADASTROS E OPERACOES ---\n");
        printf("1. Inserir Novo Evento\n");
        printf("2. Remover Evento (Apenas RESOLVIDO)\n");
        printf("3. Alterar Status para RESOLVIDO\n");
        printf("4. Atualizar Severidade\n");
        printf("0. Voltar ao Menu Principal\n");
        printf("Escolha uma opcao: ");
        if (scanf("%d", &opcao) != 1) {
            limparBuffer();
            printf("Entrada invalida! Digite um numero.\n");
            continue;
        }

        if (opcao == 1) {
            int id, severidade, tipoInput, statusInput;
            char regiao[10];
            timestamp *ts = (timestamp*)malloc(sizeof(timestamp));
            
            printf("ID do Evento: ");
            scanf("%d", &id);
            printf("Tipo (0: Transito, 1: Semaforo, 2: Energia, 3: Alagamento, 4: Incendio): ");
            scanf("%d", &tipoInput);
            printf("Severidade: ");
            scanf("%d", &severidade);
            printf("Dia e Mes (ex: 15 10): ");
            scanf("%d %d", &ts->dia, &ts->mes);
            ts->ano = 2024; ts->hora = 12; ts->minuto = 0; 

            int regiaoValida = 0;
            do{
                printf("Região (NORTE, SUL, LESTE, OESTE, CENTRO)");
                scanf("%9s", regiao);
                ajusteEntrada(regiao);

                if (strcmp(regiao, "NORTE") == 0 || 
                    strcmp(regiao, "SUL") == 0 || 
                    strcmp(regiao, "LESTE") == 0 || 
                    strcmp(regiao, "OESTE") == 0 || 
                    strcmp(regiao, "CENTRO") == 0) {
                    regiaoValida = 1;
                } else {
                    printf("Erro: Regiao invalida! Evite acentos e digite uma das 5 opcoes.\n");
                }
            } while (!regiaoValida);
            
            printf("Status (0: ATIVO, 1: RESOLVIDO): ");
            scanf("%d", &statusInput);
            
            *raiz = inserir(*raiz, id, (enum tipoEvento)tipoInput, severidade, ts, regiao, (enum status)statusInput);
            printf("Evento %d inserido com sucesso!\n", id);
            
            printf("\n--- Estrutura Atual da Arvore ---");
            imprimirArvore(*raiz, 0);
            printf("\n---------------------------------\n");
        } else if (opcao == 2) {
            int id;
            printf("ID do Evento a remover: ");
            scanf("%d", &id);
            *raiz = remover(*raiz, id);
            
            printf("\n--- Estrutura Atual da Arvore ---");
            imprimirArvore(*raiz, 0);
            printf("\n---------------------------------\n");
        }else if (opcao == 3) {    
            int id;
            printf("ID do Evento a alterar status: ");
            scanf("%d", &id);
            alterarStatus(*raiz, id);

        } else if (opcao == 4) {
            int id, sev;
            printf("ID do Evento: ");
            scanf("%d", &id);
            printf("Nova Severidade: ");
            scanf("%d", &sev);
            atualizarSeveridade(*raiz, id, sev);
        } else if (opcao != 0) {
            printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
}

void menuConsultas(No *raiz) {
    int opcao;
    do {
        printf("\n--- MENU DE CONSULTAS ---\n");
        printf("1. Buscar Evento por ID\n");
        printf("2. Buscar por Intervalo de ID\n");
        printf("3. Listar Eventos por Intervalo de Severidade\n");
        printf("0. Voltar ao Menu Principal\n");
        printf("Escolha uma opcao: ");
        if (scanf("%d", &opcao) != 1) {
            limparBuffer();
            printf("Entrada invalida! Digite um numero.\n");
            continue;
        }

        if (opcao == 1) {
            int id;
            printf("ID do Evento: ");
            scanf("%d", &id);
            No *res = buscar(raiz, id);
            if (res != NULL) {
                printf("Evento Encontrado! ID: %d | Severidade: %d | Regiao: %s | Status: %d\n", res->idEvento, res->severidade, res->regiao, res->status);
            } else {
                printf("Evento nao encontrado.\n");
            }
        } else if (opcao == 2) {
            int min, max;
            printf("ID Minimo: ");
            scanf("%d", &min);
            printf("ID Maximo: ");
            scanf("%d", &max);
            buscaPorIntervaloID(raiz, min, max);
        } else if (opcao == 3) {
            int min, max;
            printf("Severidade Minima: ");
            scanf("%d", &min);
            printf("Severidade Maxima: ");
            scanf("%d", &max);
            listarEventosSeveridade(raiz, min, max);
        } else if (opcao != 0) {
            printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
}

void menuRelatorios(No *raiz) {
    int opcao;
    do {
        printf("\n--- MENU DE RELATORIOS E METRICAS ---\n");
        printf("1. Relatorio de Eventos Ativos por Regiao\n");
        printf("2. Altura Total da Arvore\n");
        printf("3. Numero Total de Nos\n");
        printf("4. Numero de Eventos Ativos\n");
        printf("5. Fator de Balanceamento Medio\n");
        printf("6. Quantidade Total de Rotacoes (Global)\n");
        printf("0. Voltar ao Menu Principal\n");
        printf("Escolha uma opcao: ");
        if (scanf("%d", &opcao) != 1) {
            limparBuffer();
            printf("Entrada invalida! Digite um numero.\n");
            continue;
        }

        if (opcao == 1) {
            char regiao[10];
            int regiaoValida = 0; 
            //VERIFICAÇÃO DE ENTRADA DE REGIÃO (POR SER A UNICA ENTRADA DE 'STRING')
            do {
                printf("Digite a regiao para buscar (NORTE, SUL, LESTE, OESTE, CENTRO): ");
                scanf("%9s", regiao); 
                ajusteEntrada(regiao);         
                 
                if (strcmp(regiao, "NORTE") == 0 || strcmp(regiao, "SUL") == 0 || 
                    strcmp(regiao, "LESTE") == 0 || strcmp(regiao, "OESTE") == 0 || 
                    strcmp(regiao, "CENTRO") == 0) {
            
                    regiaoValida = 1; 
            
                } else {
                    printf("Erro: Regiao invalida!\n"); 
                }
        
            } while (!regiaoValida); 
    
            
            relatorioPorRegiao(raiz, regiao); 
        } else if (opcao == 2) {
            printf("Altura Total: %d\n", alturaTotal(raiz));
        } else if (opcao == 3) {
            printf("Numero Total de Nos: %d\n", contarNos(raiz));
        } else if (opcao == 4) {
            printf("Numero de Eventos Ativos: %d\n", contarEventosAtivos(raiz));
        } else if (opcao == 5) {
            printf("Fator de Balanceamento Medio: %.2f\n", fatorBalanceamentoMedio(raiz));
        } else if (opcao == 6) {
            printf("Total de Rotacoes Realizadas: %d\n", getTotalRotacoes());
        } else if (opcao != 0) {
            printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
}

int main() {
    No *raiz = NULL;
    int opcao;

    do {
        printf("\n===================================\n");
        printf("      SISTEMA DE EVENTOS AVL       \n");
        printf("===================================\n");
        printf("1. Cadastros e Operacoes\n");
        printf("2. Consultas\n");
        printf("3. Relatorios e Metricas\n");
        printf("0. Sair\n");
        printf("===================================\n");
        printf("Escolha um menu: ");
        
        if (scanf("%d", &opcao) != 1) {
            limparBuffer();
            printf("Entrada invalida! Digite um numero.\n");
            continue;
        }

        switch (opcao) {
            case 1:
                menuCadastros(&raiz);
                break;
            case 2:
                menuConsultas(raiz);
                break;
            case 3:
                menuRelatorios(raiz);
                break;
            case 0:
                printf("Saindo do sistema...\n");
                break;
            default:
                printf("Opcao invalida! Tente novamente.\n");
        }
    } while (opcao != 0);

    return 0;
}

