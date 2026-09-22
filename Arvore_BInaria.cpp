#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct No {
    int dado;
    struct No* esquerda;
    struct No* direita;
    int altura;
};

int altura(struct No* n) {
    if (n == NULL) return 0;
    return n->altura;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

struct No* criarNo(int valor) {
    struct No* novoNo = (struct No*)malloc(sizeof(struct No));
    novoNo->dado = valor;
    novoNo->esquerda = NULL;
    novoNo->direita = NULL;
    novoNo->altura = 1;
    return novoNo;
}

struct No* rotacaoDireita(struct No* y) {
    struct No* x = y->esquerda;
    struct No* T2 = x->direita;

    x->direita = y;
    y->esquerda = T2;

    y->altura = max(altura(y->esquerda), altura(y->direita)) + 1;
    x->altura = max(altura(x->esquerda), altura(x->direita)) + 1;

    return x;
}

struct No* rotacaoEsquerda(struct No* x) {
    struct No* y = x->direita;
    struct No* T2 = y->esquerda;

    y->esquerda = x;
    x->direita = T2;

    x->altura = max(altura(x->esquerda), altura(x->direita)) + 1;
    y->altura = max(altura(y->esquerda), altura(y->direita)) + 1;

    return y;
}

int obterFatorBalanceamento(struct No* n) {
    if (n == NULL) return 0;
    return altura(n->esquerda) - altura(n->direita);
}

struct No* inserir(struct No* no, int valor) {
    if (no == NULL) return criarNo(valor);

    if (valor < no->dado)
        no->esquerda = inserir(no->esquerda, valor);
    else if (valor > no->dado)
        no->direita = inserir(no->direita, valor);
    else
        return no;

    no->altura = 1 + max(altura(no->esquerda), altura(no->direita));
    int balanco = obterFatorBalanceamento(no);

    if (balanco > 1 && valor < no->esquerda->dado)
        return rotacaoDireita(no);

    if (balanco < -1 && valor > no->direita->dado)
        return rotacaoEsquerda(no);

    if (balanco > 1 && valor > no->esquerda->dado) {
        no->esquerda = rotacaoEsquerda(no->esquerda);
        return rotacaoDireita(no);
    }

    if (balanco < -1 && valor < no->esquerda->dado) {
        no->direita = rotacaoDireita(no->direita);
        return rotacaoEsquerda(no);
    }

    return no;
}

void imprimirArvoreHorizontal(struct No* raiz, int espaco) {
    int espacamento_padrao = 10;

    if (raiz == NULL) return;

    espaco += espacamento_padrao;

    imprimirArvoreHorizontal(raiz->direita, espaco);

    printf("\n");
    for (int i = espacamento_padrao; i < espaco; i++) {
        printf(" ");
    }
    printf("---> [ %d ]\n", raiz->dado);

    imprimirArvoreHorizontal(raiz->esquerda, espaco);
}

// Função auxiliar para gerar as conexões do DOT
void gerarDotRecursivo(struct No* raiz, FILE* arquivo) {
    if (raiz == NULL) return;

    if (raiz->esquerda != NULL) {
        fprintf(arquivo, "    %d -> %d;\n", raiz->dado, raiz->esquerda->dado);
        gerarDotRecursivo(raiz->esquerda, arquivo);
    } else {
        // Cria um nó nulo invisível para manter o alinhamento gráfico correto
        fprintf(arquivo, "    null_esq_%d [shape=point, style=invis];\n", raiz->dado);
        fprintf(arquivo, "    %d -> null_esq_%d [style=invis];\n", raiz->dado, raiz->dado);
    }

    if (raiz->direita != NULL) {
        fprintf(arquivo, "    %d -> %d;\n", raiz->dado, raiz->direita->dado);
        gerarDotRecursivo(raiz->direita, arquivo);
    } else {
        fprintf(arquivo, "    null_dir_%d [shape=point, style=invis];\n", raiz->dado);
        fprintf(arquivo, "    %d -> null_dir_%d [style=invis];\n", raiz->dado, raiz->dado);
    }
}

void exportarParaDOT(struct No* raiz, const char* nomeArquivo) {
    FILE* arquivo = fopen(nomeArquivo, "w");
    if (arquivo == NULL) {
        printf("\nErro ao criar o arquivo DOT!\n");
        return;
    }

    fprintf(arquivo, "digraph AVLTree {\n");
    fprintf(arquivo, "    node [shape=circle, style=filled, fillcolor=\"#a8d5e5\", fontname=\"Arial\", fontsize=14];\n");
    fprintf(arquivo, "    edge [fontname=\"Arial\"];\n");

    if (raiz == NULL) {
        fprintf(arquivo, "    \"Árvore Vazia\";\n");
    } else {
        gerarDotRecursivo(raiz, arquivo);
    }

    fprintf(arquivo, "}\n");
    fclose(arquivo);
    
    printf("\n[Sucesso] Arquivo visual '%s' gerado com sucesso!\n", nomeArquivo);
    printf("Dica: Voce pode visualizar colando o conteudo no site 'Graphviz Online' ou rodando:\n");
    printf("      dot -Tpng %s -o arvore.png\n", nomeArquivo);
}

void exibirRecorteNo(struct No* no) {
    if (no == NULL) return;

    printf("\n    +-----------------------------------------+\n");
    printf("      |         ZOOM NO TRECHO DA ARVORE        |\n");
    printf("      +-----------------------------------------+\n");
    printf("                       [ %d ] (Alvo)\n", no->dado);
    printf("                      /       \\\n");
    
    int esqVal = (no->esquerda != NULL) ? no->esquerda->dado : -1;
    int dirVal = (no->direita != NULL) ? no->direita->dado : -1;

    char bufEsq[10], bufDir[10];
    if (esqVal != -1) sprintf(bufEsq, "%d", esqVal); else sprintf(bufEsq, "NULL");
    if (dirVal != -1) sprintf(bufDir, "%d", dirVal); else sprintf(bufDir, "NULL");

    printf("                  [ %s ]     [ %s ]\n", bufEsq, bufDir);
    printf("      +-----------------------------------------+\n");
}

struct No* buscarComCaminho(struct No* raiz, int valor, int* achou) {
    if (raiz == NULL) return NULL;
    
    if (raiz->dado == valor) {
        printf(" -> [ Encontrado aqui: %d ]", raiz->dado);
        *achou = 1;
        return raiz;
    } else if (valor < raiz->dado) {
        printf(" -> [Esquerda: %d]", raiz->dado);
        return buscarComCaminho(raiz->esquerda, valor, achou);
    } else {
        printf(" -> [Direita: %d]", raiz->dado);
        return buscarComCaminho(raiz->direita, valor, achou);
    }
}

void liberarArvore(struct No* raiz) {
    if (raiz != NULL) {
        liberarArvore(raiz->esquerda);
        liberarArvore(raiz->direita);
        free(raiz);
    }
}

int main (void) {
    struct No* raiz = NULL;
    int historico[100];
    int totalDigitados = 0;
    int numero;

    printf("Digite numeros para inserir na arvore AVL (0 para parar):\n");
    while (1) {
        printf("Numero: ");
        scanf("%d", &numero);
        
        if (numero == 0) break;
        
        historico[totalDigitados] = numero;
        totalDigitados++;
        raiz = inserir(raiz, numero);
    }

    printf("\n--- ESTRUTURA DA ARVORE ---\n");
    imprimirArvoreHorizontal(raiz, 0);
    printf("\n");

    exportarParaDOT(raiz, "arvore_avl.dot");

    printf("\n--- NUMEROS DIGITADOS ---\n");
    for (int i = 0; i < totalDigitados; i++) {
        printf("%d ", historico[i]);
    }
    printf("\n");

    char continuar = 's';
    while (continuar == 's' || continuar == 'S') {
        int busca;
        printf("\nQual numero deseja buscar na arvore? ");
        scanf("%d", &busca);

        printf("Caminho de busca a partir da Raiz:");
        int foiAchado = 0;
        struct No* resultadoNo = buscarComCaminho(raiz, busca, &foiAchado);
        
        if (!foiAchado) {
            printf("\nO numero %d nao esta na arvore!\n", busca);
        } else {
            printf("\nBusca concluida com sucesso!\n");
            exibirRecorteNo(resultadoNo);
        }

        printf("Deseja buscar outro numero? (s = sim / n = nao): ");
        scanf(" %c", &continuar);
    }

    liberarArvore(raiz);
    printf("\nMemoria da arvore liberada com sucesso. Programa encerrado!\n");

    return 0;
}