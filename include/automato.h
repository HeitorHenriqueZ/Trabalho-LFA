#ifndef AUTOMATO_H
#define AUTOMATO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ============================================================================
 * CONSTANTES E LIMITES DO SISTEMA
 * ============================================================================ */
#define MAX_ESTADOS  64   /* Quantidade maxima de estados suportados por automato */
#define MAX_SIMBOLOS 32   /* Quantidade maxima de simbolos no alfabeto */
#define MAX_NOME     64   /* Tamanho maximo do nome de um estado (ex: "Q0_Q1") */
#define MAX_PALAVRA  256  /* Tamanho maximo de uma palavra de teste */

#define SIMBOLO_LAMBDA "&" /* Representacao padrao de transicao vazia (Lambda) */

/* ============================================================================
 * ESTRUTURA PRINCIPAL DO AUTOMATO (CONTRATO DO GRUPO)
 * ============================================================================
 * IMPORTANTE: Ninguem deve alterar os campos desta struct sem avisar o grupo!
 * Todas as 10 funcionalidades recebem e devolvem esta mesma estrutura.
 *
 * Nota tecnica: As matrizes usam `unsigned char` (1 byte) em vez de `int` (4 bytes)
 * para manter a struct leve (~136 KB em vez de ~540 KB) e evitar Stack Overflow
 * na pilha padrao de 1 MB do Windows.
 *
 * Como funciona o mapeamento por indices:
 *   - Os estados sao guardados em `estados[i]` (onde i vai de 0 ate qtd_estados - 1).
 *   - Os simbolos sao guardados em `alfabeto[s]` (onde s vai de 0 ate qtd_simbolos - 1).
 *   - `eh_inicial[i]` vale 1 se o estado `i` for inicial, e 0 caso contrario.
 *   - `eh_final[i]` vale 1 se o estado `i` for final, e 0 caso contrario.
 *   - `transicoes[origem][simbolo][destino]` vale 1 se existe transicao do estado
 *     `origem` lendo `alfabeto[simbolo]` para o estado `destino` (0 caso contrario).
 *   - `transicoes_lambda[origem][destino]` vale 1 se existe transicao vazia (& / L)
 *     do estado `origem` para o estado `destino` (0 caso contrario).
 */
typedef struct {
    char estados[MAX_ESTADOS][MAX_NOME];
    int qtd_estados;

    char alfabeto[MAX_SIMBOLOS][MAX_NOME];
    int qtd_simbolos;

    unsigned char eh_inicial[MAX_ESTADOS];
    unsigned char eh_final[MAX_ESTADOS];

    unsigned char transicoes[MAX_ESTADOS][MAX_SIMBOLOS][MAX_ESTADOS];
    unsigned char transicoes_lambda[MAX_ESTADOS][MAX_ESTADOS];
    int possui_lambda; /* 1 se o automato possui alguma transicao lambda, 0 se nao */
} Automato;

/* Estrutura para armazenar os automatos lidos do arquivo de entrada
 * ("automato 1" obrigatorio e "automato 2" opcional para operacoes 6, 7 e 8) */
typedef struct {
    Automato automato1;
    Automato automato2;
    int tem_automato2; /* 1 se o arquivo continha o "automato 2", 0 caso contrario */
} ArquivoAutomatos;

/* ============================================================================
 * FUNCOES UTILITARIAS JA PRONTAS (src/automato_utils.c)
 * Podem ser usadas livremente por todas as 4 partes!
 * ============================================================================ */
void inicializar_automato(Automato *af);
int buscar_estado(const Automato *af, const char *nome);
int adicionar_estado(Automato *af, const char *nome);
int buscar_simbolo(const Automato *af, const char *simbolo);
int adicionar_simbolo(Automato *af, const char *simbolo);
int eh_simbolo_lambda(const char *simbolo);
void adicionar_transicao(Automato *af, const char *origem, const char *destino, const char *simbolo);
int contar_estados_iniciais(const Automato *af);
int obter_unico_estado_inicial(const Automato *af);

/* Verifica se o automato ja e um AFD valido (1 estado inicial, sem lambda e
 * no maximo 1 transicao por par estado/simbolo). Retorna 1 se for AFD, 0 se nao. */
int eh_afd(const Automato *af);

/* Garante que o AFD tenha funcao de transicao total (cria um estado "Q_ERRO"
 * apenas se faltar transicao para algum simbolo). Usado nas Partes 3 e 4! */
Automato tornar_afd_total(const Automato *afd);

/* Unifica os alfabetos de dois automatos (garante que ambos tenham os mesmos
 * simbolos na mesma ordem de indices antes do Produto Cartesiano da Parte 4) */
void unificar_alfabetos(Automato *af1, Automato *af2);

void imprimir_automato_terminal(const Automato *af, const char *titulo);

/* Exemplos embutidos para cada parte testar SEM depender do parser (Parte 1)
 * nem das conversoes das outras partes. O resultado esperado de cada teste
 * esta comentado dentro de cada funcao em automato_utils.c. */
void carregar_exemplo_padrao(ArquivoAutomatos *dados);             /* AFN-Lambda do quadro (Parte 2: itens 2 e 5) */
void carregar_exemplo_2_afds(ArquivoAutomatos *dados);             /* 2 AFDs (Parte 4) */
void carregar_exemplo_multiplos_iniciais(ArquivoAutomatos *dados); /* AFN c/ 2 iniciais (Parte 2: item 1) */
void carregar_exemplo_afn_sem_lambda(ArquivoAutomatos *dados);     /* AFN sem lambda (Parte 3: item 3) */
void carregar_exemplo_afd_nao_minimo(ArquivoAutomatos *dados);     /* AFD nao minimo (Parte 3: item 4) */

/* ============================================================================
 * PARTE 1: PARSER DE ENTRADA E EXPORTACAO DE AUTOMATOS (src/parte1_io_teste.c)
 * Responsavel por: Leitura do JSON e Funcionalidade 10 (Exportar AFs)
 * ============================================================================ */

/* Le o arquivo no formato do quadro contendo "automato 1" e (opcional) "automato 2".
 * Retorna 1 em caso de sucesso e 0 em caso de erro. */
int carregar_automatos_arquivo(const char *caminho, ArquivoAutomatos *dados);

/* [FUNCIONALIDADE 10] Exporta um automato para um arquivo no formato JSON do quadro.
 * Retorna 1 em caso de sucesso e 0 em caso de erro. */
int exportar_automato_arquivo(const char *caminho, const Automato *af, const char *nome_automato);

/* [FUNCIONALIDADE 10] Exporta os dois automatos no mesmo arquivo, como
 * "automato 1" e "automato 2" (o arquivo pode ser lido de volta pela opcao 11).
 * Retorna 1 em caso de sucesso e 0 em caso de erro. */
int exportar_dois_automatos_arquivo(const char *caminho, const Automato *af1, const Automato *af2);

/* ============================================================================
 * PARTE 2: MULTIPLOS INICIAIS, FECHO-LAMBDA E TESTE DE PALAVRAS (src/parte2_afn_lambda.c)
 * Responsavel por: Funcionalidade 1, Funcionalidade 2 e Funcionalidade 5
 * ============================================================================ */

/* [FUNCIONALIDADE 1] Converter AFN com multiplos estados iniciais para AFN-Lambda */
Automato converter_multiplos_iniciais_para_lambda(const Automato *afn);

/* Funcao auxiliar: calcula o fecho-lambda do estado `estado_idx`, preenchendo
 * o vetor `fecho[i] = 1` para todos os estados alcancaveis apenas por transicoes lambda */
void calcular_fecho_lambda(const Automato *afn_lambda, int estado_idx, int fecho[MAX_ESTADOS]);

/* [FUNCIONALIDADE 2] Converter AFN-Lambda para AFN comum (sem transicoes vazias) */
Automato converter_afn_lambda_para_afn(const Automato *afn_lambda);

/* [FUNCIONALIDADE 5] Testa se uma unica palavra e aceita (retorna 1) ou rejeitada (0).
 * Usa `calcular_fecho_lambda` para funcionar tanto em AFD quanto em AFN / AFN-Lambda! */
int testar_palavra(const Automato *af, const char *palavra);

/* [FUNCIONALIDADE 5A] Menu para testar palavras digitadas no terminal */
void testar_palavras_terminal(const Automato *af);

/* [FUNCIONALIDADE 5B] Le varias palavras de um arquivo .txt (uma por linha) e exibe resultado */
void testar_palavras_arquivo(const Automato *af, const char *caminho_txt);

/* ============================================================================
 * PARTE 3: DETERMINIZACAO E MINIMIZACAO (src/parte3_afd_min.c)
 * Responsavel por: Funcionalidade 3 e Funcionalidade 4
 * ============================================================================ */

/* [FUNCIONALIDADE 3] Converter AFN para AFD (Construcao de Subconjuntos) */
Automato converter_afn_para_afd(const Automato *afn);

/* [FUNCIONALIDADE 4] Minimizar AFD (remocao de inalcancaveis + estados equivalentes) */
Automato minimizar_afd(const Automato *afd);

/* ============================================================================
 * PARTE 4: OPERACOES DE CONJUNTOS EM AFDs (src/parte4_operacoes.c)
 * Responsavel por: Funcionalidades 6, 7, 8 e 9
 * ============================================================================ */

/* [FUNCIONALIDADE 6] Realizar Uniao de 2 AFDs (L1 U L2) */
Automato uniao_afd(const Automato *afd1, const Automato *afd2);

/* [FUNCIONALIDADE 7] Realizar Interseccao de 2 AFDs (L1 ^ L2) */
Automato interseccao_afd(const Automato *afd1, const Automato *afd2);

/* [FUNCIONALIDADE 8] Realizar Subtracao de 2 AFDs (L1 - L2) */
Automato subtracao_afd(const Automato *afd1, const Automato *afd2);

/* [FUNCIONALIDADE 9] Realizar Complemento de 1 AFD (~L1) */
Automato complemento_afd(const Automato *afd);

#endif /* AUTOMATO_H */
