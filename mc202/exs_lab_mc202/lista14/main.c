/* ------------------------------------------------------------------
   MC202 - Estruturas de Dados - 2s2026
   Laboratorio 14: Arvore B - busca e insercao com cisao de no

   Nome:
   RA:

   Compile com:  make
   Execute com:  make teste
   ------------------------------------------------------------------ */

#include <stdio.h>
#include <stdlib.h>

/* ORDEM e o numero MAXIMO de chaves que um no pode guardar. Um no
   com k chaves tem k+1 filhas. Os vetores tem uma posicao a mais
   para acomodar o estouro momentaneo que acontece durante a
   insercao, logo antes da cisao.                                   */

#define ORDEM 3

typedef struct _arvb {
  int ordem;                       /* numero maximo de chaves no no */
  int nregs;                       /* numero de chaves guardadas */
  int chave[ORDEM + 1];            /* chaves em ordem crescente */
  struct _arvb *filha[ORDEM + 2];  /* filhas; NULL em todas se for folha */
} ArvB, NoArvB;

/* ==================================================================
   FUNCOES UTILITARIAS - JA IMPLEMENTADAS, NAO PRECISA ALTERAR
   ================================================================== */

/* Cria um no vazio, com todas as filhas NULL (portanto, uma folha) */

NoArvB *CriaNoArvB(int ordem)
{
  NoArvB *no;
  int i;

  no = (NoArvB *) malloc(sizeof(NoArvB));
  if (no == NULL) {
    fprintf(stderr, "Erro: memoria insuficiente.\n");
    exit(1);
  }
  no->ordem = ordem;
  no->nregs = 0;
  for (i = 0; i < ORDEM + 2; i++)
    no->filha[i] = NULL;

  return no;
}

void DestroiArvB(ArvB **arv)
{
  int i;

  if (*arv != NULL) {
    for (i = 0; i <= (*arv)->nregs; i++)
      DestroiArvB(&(*arv)->filha[i]);
    free(*arv);
    *arv = NULL;
  }
}

int EhFolha(NoArvB *no)
{
  return no->filha[0] == NULL;
}

/* Devolve o indice da primeira chave do no que e MAIOR OU IGUAL a
   chave procurada; devolve nregs se todas as chaves do no forem
   menores.

   Esse indice serve para as duas coisas: e a posicao onde a chave
   entraria no vetor de chaves e, ao mesmo tempo, o indice da filha
   por onde a busca deve descer.                                    */

int PosicaoNo(NoArvB *no, int chave)
{
  int i = 0;

  while (i < no->nregs && no->chave[i] < chave)
    i++;

  return i;
}

/* Imprime a arvore em pre-ordem, um no por linha, com indentacao por
   nivel: cada no aparece como [c1 c2 ...] seguido das suas filhas,
   da mais a esquerda para a mais a direita.                        */

void ImprimeArvBPreOrdem(ArvB *arv, int nivel)
{
  int i, j;

  if (arv == NULL)
    return;

  for (j = 0; j < nivel; j++)
    printf("    ");
  printf("[");
  for (i = 0; i < arv->nregs; i++)
    printf("%d%s", arv->chave[i], i < arv->nregs - 1 ? " " : "");
  printf("]\n");

  for (i = 0; i <= arv->nregs; i++)
    ImprimeArvBPreOrdem(arv->filha[i], nivel + 1);
}

int AlturaArvB(ArvB *arv)
{
  if (arv == NULL)
    return 0;

  return 1 + AlturaArvB(arv->filha[0]);
}

/* ==================================================================
   EXERCICIO 1 - BUSCA (1,5 pontos)
   ==================================================================
*/

int BuscaChaveArvB(ArvB *arv, int chave, NoArvB **achado, int *pos)
{
  if (arv==NULL)
    return 0;

  int i;
  for (i = 0; i<arv->nregs; i++){
    if (chave == arv->chave[i]){
      *achado = arv;
      *pos = i;
      return 1;
    } else if (chave < arv->chave[i]){
      return BuscaChaveArvB(arv->filha[i], chave, achado, pos);
    }
  }

  return BuscaChaveArvB(arv->filha[arv->nregs], chave, achado, pos);
}

/* ==================================================================
   EXERCICIO 2 - INSERCAO DENTRO DE UM NO (1,5 pontos)
   ==================================================================
*/

void InsereEmNo(NoArvB *no, int i, int chave, NoArvB *filha_dir)
{
    
}

/* ==================================================================
   EXERCICIO 3 - CISAO DE UM NO CHEIO (1,5 pontos)
   ==================================================================
*/

NoArvB *Cisao(NoArvB *no, int *chave_promovida)
{
  /* TODO 3 */

  return NULL;
}

/* ==================================================================
   EXERCICIO 4 - INSERCAO RECURSIVA (1,5 pontos)
   ==================================================================
*/

int InsereRec(NoArvB *no, int chave, int *chave_sobe, NoArvB **filha_sobe)
{
  /* TODO 4 */

  return 0;
}

/* ==================================================================
   FUNCAO DE ENTRADA - JA IMPLEMENTADA, NAO PRECISA ALTERAR
   ==================================================================

   Trata os dois casos que a recursao nao trata: a arvore vazia e a
   cisao da raiz, unico momento em que a altura da arvore aumenta. */

void InsereArvB(ArvB **arv, int ordem, int chave)
{
  NoArvB *filha_sobe, *nova_raiz;
  int chave_sobe;

  if (*arv == NULL) {
    *arv = CriaNoArvB(ordem);
    InsereEmNo(*arv, 0, chave, NULL);
    return;
  }

  if (InsereRec(*arv, chave, &chave_sobe, &filha_sobe)) {
    nova_raiz = CriaNoArvB(ordem);
    nova_raiz->filha[0] = *arv;
    InsereEmNo(nova_raiz, 0, chave_sobe, filha_sobe);
    *arv = nova_raiz;
  }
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
  ArvB *arv = NULL;
  NoArvB *achado;
  char cmd[8];
  int k, pos;

  while (scanf("%1s", cmd) == 1) {
    switch (cmd[0]) {

    case 'I':                                  /* insere */
      scanf("%d", &k);
      InsereArvB(&arv, ORDEM, k);
      printf("I %d (altura %d):\n", k, AlturaArvB(arv));
      ImprimeArvBPreOrdem(arv, 0);
      break;

    case 'B':                                  /* busca */
      scanf("%d", &k);
      if (BuscaChaveArvB(arv, k, &achado, &pos))
        printf("B %d: posicao %d de um no com %d chave%s\n", k, pos,
               achado->nregs, achado->nregs > 1 ? "s" : "");
      else
        printf("B %d: nao esta na arvore\n", k);
      break;

    case 'P':
      printf("P:\n");
      ImprimeArvBPreOrdem(arv, 0);
      break;

    case 'A':
      printf("A: %d\n", AlturaArvB(arv));
      break;
    }
  }

  DestroiArvB(&arv);

  return 0;
}
