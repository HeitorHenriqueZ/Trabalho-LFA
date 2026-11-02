/* ============================================================================
 * PARTE 2: MULTIPLOS INICIAIS (1), AFN-LAMBDA -> AFN (2) E TESTAR PALAVRAS (5)
 * ============================================================================
 * Arquivo exclusivo do Integrante 2.
 *
 * Responsabilidades:
 *   - [Funcionalidade 1] Converter AFN com multiplos estados iniciais p/ AFN-Lambda
 *   - [Funcionalidade 2] Converter AFN-Lambda p/ AFN (usando Fecho-Lambda)
 *   - [Funcionalidade 5] Testar palavras (por terminal e por arquivo .txt)
 * ============================================================================ */

#include "automato.h"

Automato converter_multiplos_iniciais_para_lambda(const Automato *afn) {
    /* TODO (Parte 2 - Funcionalidade 1):
     * Converter um AFN que possui mais de 1 estado inicial em um AFN-Lambda
     * com um unico estado inicial.
     *
     * Passo a passo:
     *   1. Copiar `afn` para um novo `Automato resultado = *afn;`
     *   2. Verificar quantos estados iniciais existem usando `contar_estados_iniciais(afn)`.
     *      Se for <= 1, ja possui unico estado inicial -> basta retornar `resultado`.
     *   3. Se tiver mais de 1 estado inicial:
     *      - Criar um novo estado (ex: `int novo_ini = adicionar_estado(&resultado, "Q_INI");`).
     *      - Para cada estado `i` que era inicial (`afn->eh_inicial[i] == 1`):
     *          * Desmarcar como inicial: `resultado.eh_inicial[i] = 0;`
     *          * Criar transicao lambda do novo estado para `i`:
     *            `resultado.transicoes_lambda[novo_ini][i] = 1;`
     *      - Marcar apenas `novo_ini` como inicial: `resultado.eh_inicial[novo_ini] = 1;`
     *      - Marcar `resultado.possui_lambda = 1;`
     *   4. Retornar `resultado`.
     *
     * COMO TESTAR SOZINHO: opcao [14] (AFN com 2 iniciais) -> opcao [1].
     * Esperado: novo estado inicial "Q_INI" com lambda para Q0 e Q1.
     */
    printf("[TODO - Parte 2 (Item 1)] Implementar conversao de multiplos iniciais para AFN-Lambda\n");
    return *afn;
}

void calcular_fecho_lambda(const Automato *afn_lambda, int estado_idx, int fecho[MAX_ESTADOS]) {
    /* TODO (Parte 2 - Auxiliar para Funcionalidades 2 e 5):
     * Calcular o Fecho-Lambda (E-closure) do estado `estado_idx`.
     *
     * Passo a passo (Busca em Largura / Profundidade):
     *   1. Zerar o vetor `fecho` e marcar `fecho[estado_idx] = 1`
     *      (pois todo estado alcanca a si mesmo com 0 movimentos lambda).
     *   2. Enquanto houver mudanca (ou usando uma fila/pilha):
     *      - Para cada estado `u` com `fecho[u] == 1`:
     *          * Para cada estado `v` de 0 ate `afn_lambda->qtd_estados - 1`:
     *              Se `afn_lambda->transicoes_lambda[u][v] == 1` e `fecho[v] == 0`:
     *                  `fecho[v] = 1;`
     */
    memset(fecho, 0, sizeof(int) * MAX_ESTADOS);
    if (estado_idx >= 0 && estado_idx < afn_lambda->qtd_estados) {
        fecho[estado_idx] = 1;
    }
}

Automato converter_afn_lambda_para_afn(const Automato *afn_lambda) {
    /* TODO (Parte 2 - Funcionalidade 2):
     * Converter um AFN-Lambda para um AFN sem transicoes vazias.
     *
     * Passo a passo:
     *   1. Se `contar_estados_iniciais(afn_lambda) > 1`, voce pode chamar primeiro
     *      `converter_multiplos_iniciais_para_lambda(afn_lambda)`.
     *   2. Criar um novo `Automato afn = *afn_lambda;`
     *      Zerar `afn.transicoes`, `afn.transicoes_lambda` e `afn.possui_lambda = 0`.
     *   3. Para cada estado `q` (0 ate `qtd_estados - 1`):
     *      - Calcular `fecho_q` usando `calcular_fecho_lambda(afn_lambda, q, fecho_q)`.
     *      - NOVOS ESTADOS FINAIS: Se algum estado `p` dentro de `fecho_q` era final
     *        em `afn_lambda` (`afn_lambda->eh_final[p] == 1`), entao `q` passa a ser
     *        final em `afn` (`afn.eh_final[q] = 1`).
     *      - NOVAS TRANSICOES: Para cada simbolo `s` (0 ate `qtd_simbolos - 1`):
     *          * Para cada estado `p` no `fecho_q`:
     *              Para cada estado `r` tal que `afn_lambda->transicoes[p][s][r] == 1`:
     *                  Calcular o `fecho_r` de `r`, e para todo `dest` em `fecho_r`,
     *                  marcar `afn.transicoes[q][s][dest] = 1`.
     *   4. Retornar `afn`.
     *
     * COMO TESTAR SOZINHO: opcao [13] (AFN-Lambda do quadro) -> opcao [2].
     * O resultado esperado esta comentado em `carregar_exemplo_padrao` (automato_utils.c).
     */
    printf("[TODO - Parte 2 (Item 2)] Implementar conversao de AFN-Lambda para AFN\n");
    return *afn_lambda;
}

int testar_palavra(const Automato *af, const char *palavra) {
    /* TODO (Parte 2 - Funcionalidade 5):
     * Simular a leitura da `palavra` no automato `af` (funciona para AFD, AFN e AFN-Lambda!).
     *
     * Passo a passo:
     *   1. Criar vetor `int ativos[MAX_ESTADOS] = {0};`
     *      Para cada estado `i` com `af->eh_inicial[i] == 1`:
     *          Calcular `calcular_fecho_lambda(af, i, fecho)` e unir em `ativos`.
     *   2. Para cada caractere da `palavra`:
     *      - Montar string de 1 char `char sim[2] = { palavra[k], '\0' };`
     *      - Buscar indice `int s = buscar_simbolo(af, sim);`
     *        Se `s == -1`, retornar 0 (simbolo nao pertence ao alfabeto).
     *      - Calcular `int proximos[MAX_ESTADOS] = {0};`
     *        Para cada `u` com `ativos[u] == 1`:
     *            Para cada `v` com `af->transicoes[u][s][v] == 1`:
     *                Expandir o `calcular_fecho_lambda(af, v, fecho)` dentro de `proximos`.
     *      - Copiar `proximos` para `ativos`.
     *   3. Ao final da palavra, se existir algum `u` com `ativos[u] == 1` e `af->eh_final[u] == 1`,
     *      retornar 1 (ACEITA); caso contrario, retornar 0 (REJEITA).
     *   OBS: palavra vazia ("") -> pula o passo 2 e so verifica os ativos iniciais.
     *   OBS: assume simbolos de 1 caractere (como no quadro: "a", "b").
     *
     * COMO TESTAR SOZINHO: opcao [13] -> [5] -> [2] com `exemplos/palavras_teste.txt`.
     * Esperado: a, ab, aab, bba, abab = ACEITA ; b = REJEITADA.
     */
    (void)af;
    (void)palavra;
    printf("[TODO - Parte 2 (Item 5)] Implementar simulacao da palavra \"%s\"\n", palavra);
    return 0;
}

void testar_palavras_terminal(const Automato *af) {
    char palavra[MAX_PALAVRA];
    printf("\n--- TESTE DE PALAVRAS POR TERMINAL (digite 'sair' para voltar) ---\n");
    while (1) {
        printf("Digite uma palavra (ou '&' para vazia): ");
        if (scanf("%255s", palavra) != 1) break;
        if (strcmp(palavra, "sair") == 0) break;

        int aceita = testar_palavra(af, eh_simbolo_lambda(palavra) ? "" : palavra);
        printf("Resultado para \"%s\": %s\n\n", palavra, aceita ? "ACEITA" : "REJEITADA");
    }
}

void testar_palavras_arquivo(const Automato *af, const char *caminho_txt) {
    /* TODO (Parte 2 - Funcionalidade 5B):
     * Abrir o arquivo `caminho_txt`, ler uma palavra por linha (removendo \r e \n)
     * e chamar `testar_palavra(af, linha)` imprimindo o resultado de cada uma.
     */
    (void)af;
    printf("[TODO - Parte 2 (Item 5B)] Implementar teste de palavras via arquivo .txt: %s\n", caminho_txt);
}
