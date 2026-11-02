/* ============================================================================
 * PARTE 3: CONVERSAO AFN -> AFD (3) E MINIMIZACAO DE AFD (4)
 * ============================================================================
 * Arquivo exclusivo do Integrante 3.
 *
 * Responsabilidades:
 *   - [Funcionalidade 3] Converter AFN para AFD (Construcao de Subconjuntos)
 *   - [Funcionalidade 4] Minimizar AFD
 * ============================================================================ */

#include "automato.h"

Automato converter_afn_para_afd(const Automato *afn) {
    /* TODO (Parte 3 - Funcionalidade 3):
     * Converter um AFN (sem lambda) para um AFD usando Construcao de Subconjuntos.
     *
     * DICAS IMPORTANTES (para evitar bugs):
     *   1. Como `MAX_ESTADOS` e 64, cada subconjunto de estados do AFN cabe exatamente
     *      em uma mascara de 64 bits: `unsigned long long mask` (onde o bit `(1ULL << i)`
     *      indica que o estado `i` do AFN pertence ao subconjunto).
     *   2. IDENTIFIQUE OS SUBCONJUNTOS PELA MASCARA `mask` (guardando um vetor
     *      `unsigned long long mascaras_estados[MAX_ESTADOS]`), e NAO apenas pelo nome
     *      concatenado! Assim, se um nome composto ficar grande, nunca havera colisao.
     *   3. Gere APENAS os subconjuntos alcancaveis a partir da mascara inicial usando
     *      uma fila (BFS).
     *   4. Um subconjunto `mask` e FINAL no AFD se algum estado `i` com bit 1 em `mask`
     *      tiver `afn->eh_final[i] == 1`.
     *   5. CUIDADO COM OS NOMES: `adicionar_estado` JUNTA estados de mesmo nome (se o
     *      nome ja existir, ele devolve o indice antigo). Nomes concatenados tipo
     *      "Q0_Q1_Q2_..." sao cortados em MAX_NOME (64) caracteres e dois subconjuntos
     *      diferentes podem virar o mesmo estado! Garanta nomes UNICOS, por exemplo:
     *          snprintf(nome, MAX_NOME, "S%d", qtd_subconjuntos);   // "S0", "S1", ...
     *      ou "{Q0,Q1}" apenas se tiver certeza de que cabe em MAX_NOME.
     *   6. `adicionar_estado` retorna -1 quando passa de MAX_ESTADOS (64). SEMPRE
     *      verifique: se retornar -1, imprima um aviso e pare a construcao (usar -1
     *      como indice escreve FORA da matriz e corrompe a memoria).
     *
     * PASSO A PASSO:
     *   a) `inicializar_automato(&afd);` e copiar o alfabeto:
     *      `for s: adicionar_simbolo(&afd, afn->alfabeto[s]);` (mesmos indices `s`).
     *   b) Mascara inicial = OR de `(1ULL << i)` para TODOS os `i` com `eh_inicial[i]`
     *      (assim ja funciona mesmo se o AFN tiver varios iniciais). Criar o estado,
     *      marcar `afd.eh_inicial[...] = 1` e por na fila.
     *   c) Enquanto a fila nao estiver vazia, tirar `mask` (estado `k` do AFD) e,
     *      para cada simbolo `s`:
     *        - `destino = 0`; para cada `u` em `mask`, para cada `v` com
     *          `afn->transicoes[u][s][v] == 1`: `destino |= (1ULL << v)`.
     *        - Se `destino == 0`, NAO cria transicao (AFD parcial e permitido).
     *        - Procurar `destino` em `mascaras_estados[]`; se nao achar, criar novo
     *          estado (nome unico!), marcar final (dica 4) e por na fila.
     *        - `afd.transicoes[k][s][indice_destino] = 1;`
     *   d) Use `static Automato afd;` dentro da funcao para economizar pilha.
     *
     * COMO TESTAR SOZINHO: opcao [15] (AFN sem lambda) -> opcao [3].
     * Esperado: 3 estados ({Q0}, {Q0,Q1}, {Q0,Q2}), so {Q0,Q2} final. O resultado
     * completo esta comentado em `carregar_exemplo_afn_sem_lambda` (automato_utils.c).
     */
    printf("[TODO - Parte 3 (Item 3)] Implementar conversao de AFN para AFD\n");
    return *afn;
}

Automato minimizar_afd(const Automato *afd) {
    /* TODO (Parte 3 - Funcionalidade 4):
     * Minimizar um AFD usando o algoritmo de Myhill-Nerode (Tabela de Equivalencia).
     *
     * Passo a passo:
     *   1. Remover estados INALCANCAVEIS a partir do estado inicial do AFD (usando BFS/DFS).
     *   2. Chamar `Automato afd_total = tornar_afd_total(&afd_alcancavel);`
     *      (a funcao `tornar_afd_total` ja esta pronta em `automato_utils.c`!).
     *   3. Criar matriz `unsigned char distintos[MAX_ESTADOS][MAX_ESTADOS]` zerada:
     *      - Base: marcar `distintos[i][j] = 1` sempre que `eh_final[i] != eh_final[j]`.
     *      - Repetir em loop ate nenhuma nova marcacao acontecer:
     *          Para cada par `(i, j)` ainda nao marcado (`distintos[i][j] == 0`):
     *              Para cada simbolo `s`:
     *                  Seja `di` o destino de `i` com `s` e `dj` o destino de `j` com `s`.
     *                  Se `distintos[di][dj] == 1`, entao marcar `distintos[i][j] = 1`
     *                  e `distintos[j][i] = 1`.
     *   4. Agrupar estados equivalentes (`distintos[i][j] == 0`) em um unico estado
     *      no novo AFD minimo e reconstruir as transicoes:
     *        - Crie um vetor `grupo[i]` = indice do novo estado de cada estado antigo.
     *        - Copie o alfabeto (`adicionar_simbolo`) para o AFD minimo.
     *        - O grupo que contem o estado inicial antigo e o NOVO inicial.
     *        - Um grupo e final se seus estados forem finais (todos sao iguais).
     *        - Transicao: `min.transicoes[grupo[i]][s][grupo[destino(i,s)]] = 1`.
     *   5. (Opcional) Se o Q_ERRO criado no passo 2 sobrar no AFD minimo e nao for
     *      final, pode remove-lo para deixar o resultado mais limpo.
     *   OBS: use `static` nas matrizes/automatos locais para economizar pilha.
     *
     * COMO TESTAR SOZINHO: opcao [16] (AFD nao minimo) -> opcao [4].
     * Esperado: 2 estados: {A,C} (inicial) e {B} (final). D some (inalcancavel).
     */
    printf("[TODO - Parte 3 (Item 4)] Implementar minimizacao de AFD\n");
    return *afd;
}
