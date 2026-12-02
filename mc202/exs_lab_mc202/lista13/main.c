/* ------------------------------------------------------------------
   MC202 - Estruturas de Dados - 2s2026
   Laboratorio 13: Espalhamento (tabela hash) com endereco aberto

   Nome:
   RA:

   Compile com:  make
   Execute com:  make teste
   ------------------------------------------------------------------ */

#include <stdio.h>
#include <stdlib.h>

/* Tabela de espalhamento com tratamento de colisao por ENDERECO
   ABERTO: quando a posicao calculada ja esta ocupada, procura-se
   outra posicao dentro da propria tabela, segundo uma sequencia de
   sondagem.

   As chaves sao inteiros ESTRITAMENTE POSITIVOS, o que permite usar
   dois valores especiais no vetor:                                 */

#define LIVRE     0    /* posicao nunca usada */
#define REMOVIDA (-1)  /* posicao que ja teve uma chave, depois removida */

#define M 11           /* tamanho da tabela (primo) */

typedef struct _hash {
  int *valor;   /* vetor das chaves */
  int  m;       /* tamanho da tabela */
} Hash;

/* ==================================================================
   FUNCOES UTILITARIAS - JA IMPLEMENTADAS, NAO PRECISA ALTERAR
   ================================================================== */

Hash *CriaTabelaHash(int m)
{
  Hash *H;
  int i;

  H = (Hash *) malloc(sizeof(Hash));
  if (H == NULL) {
    fprintf(stderr, "Erro: memoria insuficiente.\n");
    exit(1);
  }
  H->valor = (int *) malloc(m * sizeof(int));
  if (H->valor == NULL) {
    fprintf(stderr, "Erro: memoria insuficiente.\n");
    exit(1);
  }
  for (i = 0; i < m; i++)
    H->valor[i] = LIVRE;
  H->m = m;

  return H;
}

void DestroiTabelaHash(Hash **H)
{
  if (H != NULL && *H != NULL) {
    free((*H)->valor);
    free(*H);
    *H = NULL;
  }
}

/* Imprime a tabela inteira: ponto para posicao livre e x para
   posicao removida */

void ImprimeTabelaHash(Hash *H)
{
  int i;

  printf("     ");
  for (i = 0; i < H->m; i++)
    printf("%4d", i);
  printf("\n    ");
  for (i = 0; i < H->m; i++)
    printf("----");
  printf("\n     ");
  for (i = 0; i < H->m; i++) {
    if (H->valor[i] == LIVRE)
      printf("   .");
    else if (H->valor[i] == REMOVIDA)
      printf("   x");
    else
      printf("%4d", H->valor[i]);
  }
  printf("\n");
}

/* Segunda funcao de espalhamento, usada no re-espalhamento duplo:

       h2(k) = 1 + (k mod (m-2))

   Ela nunca devolve 0 (o que faria a sondagem ficar parada na mesma
   posicao) e, como m e primo e m-2 < m, o passo h2(k) nunca divide
   m - o que garante que a sondagem percorra a tabela inteira.      */

int Espalha2(int chave, int m)
{
  return 1 + (chave % (m - 2));
}

/* ==================================================================
   EXERCICIO 1 - FUNCAO DE ESPALHAMENTO (0,5 ponto)
   ==================================================================
*/
int Espalha(int chave, int m)
{
  /* TODO 1 */

  return 0;
}

/* ==================================================================
   EXERCICIO 2 - INSERCAO COM SONDAGEM LINEAR (1,5 pontos)
   ==================================================================
*/
int InsereLinear(Hash *H, int chave)
{
  /* TODO 2 */

  return -1;
}

/* ==================================================================
   EXERCICIO 3 - BUSCA COM SONDAGEM LINEAR (1,0 ponto)
   ==================================================================
*/
int BuscaLinear(Hash *H, int chave)
{
  /* TODO 3 */

  return -1;
}

/* ==================================================================
   EXERCICIO 4 - REMOCAO (1,5 pontos)
   ==================================================================
*/
int RemoveLinear(Hash *H, int chave)
{
  /* TODO 4 */

  return 0;
}

/* ==================================================================
   EXERCICIO 5 - INSERCAO COM RE-ESPALHAMENTO DUPLO (1,5 pontos) (Função Espalha2)
   ==================================================================
*/
int InsereDupla(Hash *H, int chave)
{
  /* TODO 5 */

  return -1;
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
  Hash *H;
  char cmd[8];
  int m, k, s;

  H = CriaTabelaHash(M);

  while (scanf("%1s", cmd) == 1) {
    switch (cmd[0]) {

    case 'M':                                  /* recria a tabela vazia */
      scanf("%d", &m);
      DestroiTabelaHash(&H);
      H = CriaTabelaHash(m);
      printf("M %d:\n", m);
      break;

    case 'H':                                  /* mostra h(k) e h2(k) */
      scanf("%d", &k);
      printf("H %d: h=%d h2=%d\n", k, Espalha(k, H->m), Espalha2(k, H->m));
      break;

    case 'I':                                  /* insercao com sondagem linear */
      scanf("%d", &k);
      s = InsereLinear(H, k);
      if (s < 0)
        printf("I %d: tabela cheia\n", k);
      else
        printf("I %d: %d %s\n", k, s, s > 1 ? "sondagens" : "sondagem");
      break;

    case 'J':                                  /* insercao com duplo espalhamento */
      scanf("%d", &k);
      s = InsereDupla(H, k);
      if (s < 0)
        printf("J %d: tabela cheia\n", k);
      else
        printf("J %d: %d %s\n", k, s, s > 1 ? "sondagens" : "sondagem");
      break;

    case 'B':
      scanf("%d", &k);
      printf("B %d: %d\n", k, BuscaLinear(H, k));
      break;

    case 'R':
      scanf("%d", &k);
      printf("R %d: %s\n", k, RemoveLinear(H, k) ? "removida" : "nao estava");
      break;

    case 'P':
      printf("P:\n");
      ImprimeTabelaHash(H);
      break;
    }
  }

  DestroiTabelaHash(&H);

  return 0;
}