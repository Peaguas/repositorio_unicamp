/* ------------------------------------------------------------------
   MC202 - Estruturas de Dados - 2s2026
   Laboratorio 12: Grafos - percursos e componentes conexas

   Nome: Pedro Henrique de Araujo Matos
   RA: 306540

   Compile com:  make
   Execute com:  make teste
   ------------------------------------------------------------------ */

#include <stdio.h>
#include <stdlib.h>

/* Cores que indicam a situacao de um no em relacao a estrutura
   auxiliar (fila ou pilha) usada pelo percurso.                    */

#define BRANCO 0    /* nunca foi visitado */
#define CINZA  1    /* ja foi descoberto, mas ainda nao foi processado */
#define PRETO  2    /* ja foi processado */

#define SEM_PRED (-1)

/* Grafo com representacao estatica por listas de adjacencia: cada no
   guarda o vetor adj com os INDICES dos seus vizinhos e o numero m
   de vizinhos.                                                     */

typedef struct _no_grafo {
  char nome;
  int  valor;        /* informacao associada ao no (nao usada neste lab) */
  int *adj, m;       /* indices dos adjacentes e quantos sao */
  int  cor;          /* BRANCO, CINZA ou PRETO durante um percurso */
  int  pred;         /* indice do predecessor no percurso */
  int  rotulo;       /* numero da componente conexa do no */
} NoGrafo;

typedef struct _grafo {
  NoGrafo *no;
  int      n;        /* numero de nos */
} Grafo;

/* Fila circular de indices de nos, usada no percurso em largura */

typedef struct _fila {
  int *val;
  int  ini, fim, qtde, tam_max;
} Fila;

/* ==================================================================
   FUNCOES UTILITARIAS - JA IMPLEMENTADAS, NAO PRECISA ALTERAR
   ================================================================== */

/* Le o grafo da ENTRADA PADRAO, no formato

       n
       nome valor m  adj1 adj2 ... adjm     (uma linha por no)

   onde n e o numero de nos e os adjacentes sao dados pelos indices
   (o primeiro no e o indice 0).                                    */

Grafo *LeGrafo(void)
{
  Grafo *G;
  int u, i;

  G = (Grafo *) malloc(sizeof(Grafo));
  if (G == NULL || scanf("%d", &G->n) != 1) {
    fprintf(stderr, "Erro de leitura.\n");
    exit(1);
  }

  G->no = (NoGrafo *) malloc(G->n * sizeof(NoGrafo));
  if (G->no == NULL) {
    fprintf(stderr, "Erro: memoria insuficiente.\n");
    exit(1);
  }

  for (u = 0; u < G->n; u++) {
    if (scanf(" %c %d %d", &G->no[u].nome, &G->no[u].valor,
              &G->no[u].m) != 3) {
      fprintf(stderr, "Erro de leitura no no %d.\n", u);
      exit(1);
    }

    G->no[u].adj = NULL;
    if (G->no[u].m > 0) {
      G->no[u].adj = (int *) malloc(G->no[u].m * sizeof(int));
      for (i = 0; i < G->no[u].m; i++)
        if (scanf("%d", &G->no[u].adj[i]) != 1) {
          fprintf(stderr, "Erro de leitura da adjacencia.\n");
          exit(1);
        }
    }

    G->no[u].cor    = BRANCO;
    G->no[u].pred   = SEM_PRED;
    G->no[u].rotulo = 0;
  }

  return G;
}

void DestroiGrafo(Grafo **G)
{
  int u;

  if (G != NULL && *G != NULL) {
    for (u = 0; u < (*G)->n; u++)
      free((*G)->no[u].adj);
    free((*G)->no);
    free(*G);
    *G = NULL;
  }
}

void ImprimeGrafo(Grafo *G)
{
  int u, i;

  for (u = 0; u < G->n; u++) {
    printf("  %c (indice %d): ", G->no[u].nome, u);
    for (i = 0; i < G->no[u].m; i++)
      printf("%c ", G->no[G->no[u].adj[i]].nome);
    if (G->no[u].m == 0)
      printf("(nenhum vizinho)");
    printf("\n");
  }
}

/* Volta todos os nos ao estado inicial, antes de um novo percurso */

void InicializaBusca(Grafo *G)
{
  int u;

  for (u = 0; u < G->n; u++) {
    G->no[u].cor  = BRANCO;
    G->no[u].pred = SEM_PRED;
  }
}

/* Imprime, para cada no ja visitado, quem foi o seu predecessor.
   O conjunto dessas ligacoes forma a arvore do percurso.           */

void ImprimePredecessores(Grafo *G)
{
  int u;

  printf("  no:   ");
  for (u = 0; u < G->n; u++)
    printf("%c ", G->no[u].nome);
  printf("\n  pred: ");
  for (u = 0; u < G->n; u++) {
    if (G->no[u].pred == SEM_PRED)
      printf("- ");
    else
      printf("%c ", G->no[G->no[u].pred].nome);
  }
  printf("\n");
}

Fila *CriaFila(int tam_max)
{
  Fila *F;

  F = (Fila *) malloc(sizeof(Fila));
  if (F == NULL) {
    fprintf(stderr, "Erro: memoria insuficiente.\n");
    exit(1);
  }
  F->val = (int *) malloc(tam_max * sizeof(int));
  if (F->val == NULL) {
    fprintf(stderr, "Erro: memoria insuficiente.\n");
    exit(1);
  }
  F->ini = F->fim = F->qtde = 0;
  F->tam_max = tam_max;

  return F;
}

void DestroiFila(Fila **F)
{
  if (F != NULL && *F != NULL) {
    free((*F)->val);
    free(*F);
    *F = NULL;
  }
}

int FilaVazia(Fila *F)
{
  return F->qtde == 0;
}

void InsereFila(Fila *F, int u)
{
  if (F->qtde == F->tam_max)
    return;

  F->val[F->fim] = u;
  F->fim = (F->fim + 1) % F->tam_max;
  F->qtde++;
}

int RemoveFila(Fila *F)
{
  int u;

  if (F->qtde == 0)
    return -1;

  u = F->val[F->ini];
  F->ini = (F->ini + 1) % F->tam_max;
  F->qtde--;

  return u;
}

/*  ==================================================================
    EXERCICIO 1 - PERCURSO EM LARGURA (2,0 pontos)
    ==================================================================

    Percorre o grafo em largura a partir do no de indice inicio,
    imprimindo o nome de cada no NO MOMENTO EM QUE ELE SAI DA FILA,
    seguido de um espaco.

    Preencha tambem o campo pred de cada no descoberto: o predecessor
    de v e o no u a partir do qual v foi descoberto.

    Algoritmo:

        cor[inicio] <- CINZA e insira inicio na fila
        enquanto a fila nao estiver vazia:
            u <- remove da fila
            cor[u] <- PRETO e imprima o nome de u
            para cada v adjacente a u, na ordem do vetor adj:
                se cor[v] == BRANCO:
                    cor[v] <- CINZA
                    pred[v] <- u
                    insira v na fila

    As cores existem para que cada no entre na fila UMA UNICA VEZ. Um
    no CINZA ja esta na fila esperando; um no PRETO ja saiu dela.

    A fila F chega pronta e vazia, e o grafo ja foi inicializado.    */

void PercursoLargura(Grafo *G, int inicio, Fila *F)
{
    G->no[inicio].cor = CINZA;
    InsereFila(F, inicio);
    while(!FilaVazia(F)){
        int u = RemoveFila(F);
        G->no[u].cor = PRETO;
        printf("%c ", G->no[u].nome);
        for (int v = 0; v < G->no[u].m; v++){
            if (G->no[G->no[u].adj[v]].cor == BRANCO){
                G->no[G->no[u].adj[v]].cor = CINZA;
                G->no[G->no[u].adj[v]].pred = u;
                InsereFila(F, G->no[u].adj[v]);
            }
        }
    }
}

/*  ==================================================================
    EXERCICIO 2 - PERCURSO EM PROFUNDIDADE (2,0 pontos)
    ==================================================================

    Visita recursivamente o no u e tudo o que for alcancavel a partir
    dele, imprimindo o nome de cada no no momento em que ele e
    visitado, seguido de um espaco.

    Algoritmo:

        cor[u] <- CINZA e imprima o nome de u
        para cada v adjacente a u, na ordem do vetor adj:
            se cor[v] == BRANCO:
                pred[v] <- u
                visite v recursivamente
        cor[u] <- PRETO

    Aqui quem faz o papel da fila e a PILHA DE ATIVACAO da recursao:
    e ela que guarda os nos cujo processamento ainda nao terminou.   */

void VisitaProfundidade(Grafo *G, int u)
{
    G->no[u].cor = CINZA;
    printf("%c ", G->no[u].nome);
    for (int v = 0; v < G->no[u].m; v++){
        if (G->no[G->no[u].adj[v]].cor == BRANCO){
            G->no[G->no[u].adj[v]].pred = u;
            VisitaProfundidade(G, G->no[u].adj[v]);
        }
    }
    G->no[u].cor = PRETO;
}

/*  ==================================================================
    EXERCICIO 3 - COMPONENTES CONEXAS (2,0 pontos)
    ==================================================================

    MarcaComponente atribui o rotulo dado ao no u e a todos os nos
    alcancaveis a partir dele. E o mesmo percurso em profundidade do
    exercicio anterior, mas SEM IMPRIMIR nada: em vez de imprimir,
    ele escreve em G->no[u].rotulo.

    ContaComponentes percorre todos os nos do grafo e, para cada no
    ainda BRANCO, chama MarcaComponente com um rotulo novo. No final,
    devolve quantas componentes existem.

        InicializaBusca(G)
        ncomp <- 0
        para u de 0 ate n-1:
            se cor[u] == BRANCO:
                ncomp <- ncomp + 1
                MarcaComponente(G, u, ncomp)
        devolva ncomp                                                */

void MarcaComponente(Grafo *G, int u, int rotulo)
{
    G->no[u].cor = CINZA;
    G->no[u].rotulo = rotulo;
    for (int i = 0; i < G->no[u].m; i++){
        int v = G->no[u].adj[i];
        if (G->no[v].cor == BRANCO) {
            MarcaComponente(G, v, rotulo);
        }
    }
    G->no[u].cor = PRETO;
}

int ContaComponentes(Grafo *G)
{
    InicializaBusca(G);
    int ncomp = 0;
    for (int u = 0; u < G->n; u++){
        if (G->no[u].cor == BRANCO){
            ncomp = ncomp+1;
            MarcaComponente(G, u, ncomp);
        }
    }
    return ncomp;
}

/* ==================================================================
   PROGRAMA PRINCIPAL - JA IMPLEMENTADO, NAO PRECISA ALTERAR

   Le comandos da entrada padrao ate o fim do arquivo e imprime o
   resultado de cada um na saida padrao. E este formato que o Susy
   usa para corrigir: cada caso de teste e um arquivo de entrada com
   a saida esperada correspondente.
   ================================================================== */

int main(void)
{
  Grafo *G;
  Fila  *F;
  char cmd[8];
  int u, inicio, ncomp;

  G = LeGrafo();
  F = CriaFila(G->n);

  while (scanf("%1s", cmd) == 1) {
    switch (cmd[0]) {

    case 'G':                                  /* imprime o grafo */
      printf("G:\n");
      ImprimeGrafo(G);
      break;

    case 'L':                                  /* percurso em largura */
      scanf("%d", &inicio);
      InicializaBusca(G);
      printf("L %c: ", G->no[inicio].nome);
      PercursoLargura(G, inicio, F);
      printf("\n");
      ImprimePredecessores(G);
      break;

    case 'P':                                  /* percurso em profundidade */
      scanf("%d", &inicio);
      InicializaBusca(G);
      printf("P %c: ", G->no[inicio].nome);
      VisitaProfundidade(G, inicio);
      printf("\n");
      ImprimePredecessores(G);
      break;

    case 'C':                                  /* componentes conexas */
      ncomp = ContaComponentes(G);
      printf("C: %d componentes\n", ncomp);
      for (u = 0; u < G->n; u++)
        printf("  %c: %d\n", G->no[u].nome, G->no[u].rotulo);
      break;
    }
  }

  DestroiFila(&F);
  DestroiGrafo(&G);

  return 0;
}
