/* ============================================================================
 * PARTE 4: OPERACOES DE CONJUNTOS EM AFDs (6, 7, 8 e 9)
 * ============================================================================
 * Arquivo exclusivo do Integrante 4.
 *
 * Responsabilidades:
 *   - [Funcionalidade 6] Realizar Uniao de 2 AFDs (AFD - 2)
 *   - [Funcionalidade 7] Realizar Interseccao de 2 AFDs (AFD - 2)
 *   - [Funcionalidade 8] Realizar Subtracao de 2 AFDs (AFD - 2)
 *   - [Funcionalidade 9] Realizar Complemento de 1 AFD (AFD - 1)
 * ============================================================================ */

#include "automato.h"

/* DICA DE OURO PARA OS ITENS 6, 7 E 8 (PRODUTO CARTESIANO):
 * Os tres usam EXATAMENTE O MESMO ALGORITMO!
 *
 * Passo a passo seguro (sem bugs de alfabeto ou estouro de estados):
 *   1. Copiar os AFDs para variaveis `static` (cada Automato tem ~138 KB):
 *      `static Automato a1, a2, r;`  `a1 = *afd1;  a2 = *afd2;  inicializar_automato(&r);`
 *   2. Chamar `unificar_alfabetos(&a1, &a2);` (ja pronta em `automato_utils.c`!)
 *      para garantir que os dois AFDs tenham os mesmos simbolos nos mesmos indices `s`.
 *   3. Chamar `a1 = tornar_afd_total(&a1);` e `a2 = tornar_afd_total(&a2);`
 *      (tambem ja pronta em `automato_utils.c`!).
 *      Depois copiar o alfabeto para o resultado: `for s: adicionar_simbolo(&r, a1.alfabeto[s]);`
 *   4. Usar uma matriz `static int id_par[MAX_ESTADOS][MAX_ESTADOS]` (inicializada com -1
 *      a cada chamada, ex: `memset(id_par, -1, sizeof(id_par));`) e uma fila (BFS)
 *      comecando pelo par `(ini1, ini2)` (use `obter_unico_estado_inicial`). Esse primeiro
 *      par vira o estado INICIAL do resultado: `r.eh_inicial[id_par[ini1][ini2]] = 1;`
 *      Crie APENAS os pares `(i, j)` que forem alcancaveis!
 *   5. Para cada par `(i, j)` na fila e para cada simbolo `s`:
 *      - Descobrir `dest1` em `a1` e `dest2` em `a2` para o simbolo `s`
 *        (como os dois sao TOTAIS, sempre existe exatamente 1 destino).
 *      - Se `id_par[dest1][dest2] == -1`, criar o novo estado no AFD resultado e por na fila.
 *      - Ligar a transicao do estado `id_par[i][j]` com `s` para `id_par[dest1][dest2]`.
 *   6. Definir se o estado `id_par[i][j]` e final de acordo com a operacao:
 *      - Uniao (6):       a1.eh_final[i] || a2.eh_final[j]
 *      - Interseccao (7): a1.eh_final[i] && a2.eh_final[j]
 *      - Subtracao (8):   a1.eh_final[i] && !a2.eh_final[j]
 *
 * CUIDADOS IMPORTANTES:
 *   - O produto pode passar de MAX_ESTADOS (ex: 9 x 9 = 81 pares). `adicionar_estado`
 *     retorna -1 nesse caso: SEMPRE verifique antes de usar o indice! Usar -1 em
 *     `r.transicoes[k][s][-1]` escreve FORA da matriz e corrompe a memoria.
 *   - `adicionar_estado` JUNTA estados de mesmo nome. Use um formato de nome que
 *     nao gere ambiguidade, ex: snprintf(nome, MAX_NOME, "(%s,%s)", a1.estados[i], a2.estados[j]);
 *   - Pilha: por isso os passos 1 e 4 usam `static` (sem isso a funcao chega a ~550 KB).
 *
 * COMO TESTAR SOZINHO: opcao [12] (2 AFDs: A1 = termina em 'a', A2 = termina em 'b'):
 *   [6] Uniao       -> 3 estados; finais (Q1,P0) e (Q0,P1)
 *   [7] Interseccao -> 3 estados; NENHUM final (nao da para terminar em 'a' e 'b')
 *   [8] Subtracao   -> 3 estados; final so (Q1,P0)
 *   [9] Complemento -> 2 estados; final so Q0 (aceita vazio e o que termina em 'b')
 */

Automato uniao_afd(const Automato *afd1, const Automato *afd2) {
    /* TODO (Parte 4 - Funcionalidade 6):
     * Realizar a Uniao de `afd1` e `afd2` (aceita se aceito por afd1 OU por afd2).
     */
    (void)afd2;
    printf("[TODO - Parte 4 (Item 6)] Implementar Uniao de 2 AFDs\n");
    return *afd1;
}

Automato interseccao_afd(const Automato *afd1, const Automato *afd2) {
    /* TODO (Parte 4 - Funcionalidade 7):
     * Realizar a Interseccao de `afd1` e `afd2` (aceita se aceito por afd1 E por afd2).
     */
    (void)afd2;
    printf("[TODO - Parte 4 (Item 7)] Implementar Interseccao de 2 AFDs\n");
    return *afd1;
}

Automato subtracao_afd(const Automato *afd1, const Automato *afd2) {
    /* TODO (Parte 4 - Funcionalidade 8):
     * Realizar a Subtracao `afd1 - afd2` (aceita se aceito por afd1 E NAO aceito por afd2).
     */
    (void)afd2;
    printf("[TODO - Parte 4 (Item 8)] Implementar Subtracao de 2 AFDs\n");
    return *afd1;
}

Automato complemento_afd(const Automato *afd) {
    /* TODO (Parte 4 - Funcionalidade 9):
     * Realizar o Complemento de `afd`:
     *   1. Chamar `Automato comp = tornar_afd_total(afd);` (ja pronta em `automato_utils.c`)
     *   2. Para cada estado `i` de 0 ate `comp.qtd_estados - 1`:
     *          `comp.eh_final[i] = !comp.eh_final[i];`
     *   3. Retornar `comp`.
     */
    printf("[TODO - Parte 4 (Item 9)] Implementar Complemento de 1 AFD\n");
    return *afd;
}
