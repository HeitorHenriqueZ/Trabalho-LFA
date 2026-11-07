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

/* ============================================================================
 * [FUNCIONALIDADE 1] AFN COM MULTIPLOS INICIAIS -> AFN-LAMBDA
 * ============================================================================
 * Cria um novo estado inicial unico com transicoes lambda para cada um dos
 * antigos iniciais, que deixam de ser iniciais. A linguagem nao muda: a partir
 * do novo estado, o automato pode "escolher" (sem ler nada) por qual dos
 * antigos iniciais comecar.
 *
 * Exemplo [14] -> [1]: iniciais {Q0, Q1} viram  Q_INI --&--> Q0  e  Q_INI --&--> Q1. */
Automato converter_multiplos_iniciais_para_lambda(const Automato *afn) {
    static Automato resultado; /* static: cada Automato tem ~138 KB */
    resultado = *afn;

    if (contar_estados_iniciais(afn) <= 1) {
        return resultado; /* ja tem um unico estado inicial (ou nenhum) */
    }

    /* Nome que ainda nao existe no automato: "Q_INI", "Q_INI1", "Q_INI2", ...
     * (se reaproveitasse um estado ja existente, mudaria a linguagem) */
    char nome[MAX_NOME];
    strcpy(nome, "Q_INI");
    for (int n = 1; buscar_estado(&resultado, nome) != -1; n++) {
        snprintf(nome, MAX_NOME, "Q_INI%d", n);
    }

    int novo_ini = adicionar_estado(&resultado, nome);
    if (novo_ini == -1) {
        printf("[ERRO] Nao ha espaco para criar o novo estado inicial (limite de %d estados).\n",
               MAX_ESTADOS);
        return resultado;
    }

    for (int i = 0; i < afn->qtd_estados; i++) {
        if (afn->eh_inicial[i]) {
            resultado.eh_inicial[i] = 0;
            resultado.transicoes_lambda[novo_ini][i] = 1;
        }
    }
    resultado.eh_inicial[novo_ini] = 1;
    resultado.possui_lambda = 1;
    return resultado;
}

/* ============================================================================
 * FECHO-LAMBDA (auxiliar das Funcionalidades 2 e 5)
 * ============================================================================
 * fecho[i] = 1 para todo estado `i` alcancavel a partir de `estado_idx` usando
 * apenas transicoes lambda (incluindo o proprio `estado_idx`).
 * Busca em profundidade com pilha: cada estado entra na pilha no maximo uma
 * vez, entao ciclos de lambda (Q1 -&-> Q2 -&-> Q1) nao causam loop infinito.
 *
 * Exemplo do quadro [13]: F(Q0) = {Q0}, F(Q1) = {Q1, Q2}, F(Q2) = {Q2}. */
void calcular_fecho_lambda(const Automato *afn_lambda, int estado_idx, int fecho[MAX_ESTADOS]) {
    memset(fecho, 0, sizeof(int) * MAX_ESTADOS);
    if (estado_idx < 0 || estado_idx >= afn_lambda->qtd_estados) {
        return;
    }

    int pilha[MAX_ESTADOS];
    int topo = 0;
    fecho[estado_idx] = 1;
    pilha[topo++] = estado_idx;

    while (topo > 0) {
        int u = pilha[--topo];
        for (int v = 0; v < afn_lambda->qtd_estados; v++) {
            if (afn_lambda->transicoes_lambda[u][v] && !fecho[v]) {
                fecho[v] = 1;
                pilha[topo++] = v;
            }
        }
    }
}

/* Une o fecho-lambda de `estado` dentro do conjunto `conjunto`. */
static void unir_fecho(const Automato *af, int estado, int conjunto[MAX_ESTADOS]) {
    int fecho[MAX_ESTADOS];
    calcular_fecho_lambda(af, estado, fecho);
    for (int i = 0; i < af->qtd_estados; i++) {
        if (fecho[i]) conjunto[i] = 1;
    }
}

/* ============================================================================
 * [FUNCIONALIDADE 2] AFN-LAMBDA -> AFN
 * ============================================================================
 * Para cada estado q e simbolo s:
 *   delta'(q, s) = F( delta( F(q), s ) )
 *   (fecho de q -> le s -> fecho de cada destino)
 * q passa a ser FINAL se algum estado de F(q) era final.
 * Os estados e os iniciais continuam os mesmos; as transicoes lambda somem.
 *
 * Exemplo [13] -> [2]: finais Q1 e Q2; transicoes Q0-a->Q0, Q0-a->Q1, Q0-a->Q2,
 * Q0-b->Q0 e Q1-b->Q2. */
Automato converter_afn_lambda_para_afn(const Automato *afn_lambda) {
    static Automato afn;
    static int fechos[MAX_ESTADOS][MAX_ESTADOS]; /* fechos[q] = F(q), calculado uma vez */
    int n = afn_lambda->qtd_estados;

    for (int q = 0; q < n; q++) {
        calcular_fecho_lambda(afn_lambda, q, fechos[q]);
    }

    afn = *afn_lambda;
    memset(afn.transicoes, 0, sizeof(afn.transicoes));
    memset(afn.transicoes_lambda, 0, sizeof(afn.transicoes_lambda));
    afn.possui_lambda = 0;

    for (int q = 0; q < n; q++) {
        /* Novo final: algum estado do fecho de q era final */
        for (int p = 0; p < n; p++) {
            if (fechos[q][p] && afn_lambda->eh_final[p]) {
                afn.eh_final[q] = 1;
                break;
            }
        }

        /* Novas transicoes */
        for (int s = 0; s < afn_lambda->qtd_simbolos; s++) {
            /* destinos = delta(F(q), s) */
            int destinos[MAX_ESTADOS] = { 0 };
            for (int p = 0; p < n; p++) {
                if (!fechos[q][p]) continue;
                for (int r = 0; r < n; r++) {
                    if (afn_lambda->transicoes[p][s][r]) destinos[r] = 1;
                }
            }
            /* delta'(q, s) = fecho de cada destino */
            for (int r = 0; r < n; r++) {
                if (!destinos[r]) continue;
                for (int d = 0; d < n; d++) {
                    if (fechos[r][d]) afn.transicoes[q][s][d] = 1;
                }
            }
        }
    }
    return afn;
}

/* ============================================================================
 * [FUNCIONALIDADE 5] TESTE DE PALAVRAS
 * ============================================================================
 * Simula a palavra acompanhando o CONJUNTO de estados ativos (funciona para
 * AFD, AFN e AFN-Lambda):
 *   1. ativos = fecho-lambda dos estados iniciais;
 *   2. para cada simbolo lido: ativos = fecho-lambda dos destinos;
 *   3. aceita se, no fim, algum estado ativo for final.
 * Cada caractere da palavra e um simbolo (como no quadro: "a", "b").
 * Retorna 1 se ACEITA, 0 se REJEITADA (inclusive se usar simbolo fora do alfabeto). */
int testar_palavra(const Automato *af, const char *palavra) {
    int ativos[MAX_ESTADOS] = { 0 };

    for (int i = 0; i < af->qtd_estados; i++) {
        if (af->eh_inicial[i]) unir_fecho(af, i, ativos);
    }

    for (size_t k = 0; palavra[k] != '\0'; k++) {
        char simbolo[2] = { palavra[k], '\0' };
        int s = buscar_simbolo(af, simbolo);
        if (s == -1) {
            return 0; /* simbolo nao pertence ao alfabeto */
        }

        int proximos[MAX_ESTADOS] = { 0 };
        int algum_ativo = 0;
        for (int u = 0; u < af->qtd_estados; u++) {
            if (!ativos[u]) continue;
            for (int v = 0; v < af->qtd_estados; v++) {
                if (af->transicoes[u][s][v] && !proximos[v]) {
                    unir_fecho(af, v, proximos);
                    algum_ativo = 1;
                }
            }
        }
        if (!algum_ativo) {
            return 0; /* nenhum caminho continua: a palavra ja foi rejeitada */
        }
        memcpy(ativos, proximos, sizeof(ativos));
    }

    for (int u = 0; u < af->qtd_estados; u++) {
        if (ativos[u] && af->eh_final[u]) return 1;
    }
    return 0;
}

void testar_palavras_terminal(const Automato *af) {
    char palavra[MAX_PALAVRA];
    printf("\n--- TESTE DE PALAVRAS POR TERMINAL (digite 'sair' para voltar) ---\n");
    while (1) {
        printf("Digite uma palavra ('&' = vazia, 'sair' = voltar ao menu): ");
        if (scanf("%255s", palavra) != 1) break;
        if (strcmp(palavra, "sair") == 0) break;

        int aceita = testar_palavra(af, eh_simbolo_lambda(palavra) ? "" : palavra);
        printf("Resultado para \"%s\": %s\n\n", palavra, aceita ? "ACEITA" : "REJEITADA");
    }
}

/* [FUNCIONALIDADE 5B] Uma palavra por linha. Uma linha com "&" e a palavra
 * vazia; linhas em branco sao ignoradas. */
void testar_palavras_arquivo(const Automato *af, const char *caminho_txt) {
    FILE *arq = fopen(caminho_txt, "r");
    if (arq == NULL) {
        printf("[ERRO] Nao foi possivel abrir o arquivo \"%s\".\n", caminho_txt);
        return;
    }

    printf("\n--- TESTE DE PALAVRAS DO ARQUIVO \"%s\" ---\n", caminho_txt);

    char linha[MAX_PALAVRA + 2]; /* palavra + '\n' + '\0' */
    int num_linha = 0, aceitas = 0, rejeitadas = 0;

    while (fgets(linha, sizeof(linha), arq) != NULL) {
        num_linha++;
        size_t tam = strlen(linha);

        /* Linha maior que MAX_PALAVRA: descarta o resto e avisa */
        if (tam > 0 && linha[tam - 1] != '\n' && !feof(arq)) {
            int c;
            while ((c = fgetc(arq)) != '\n' && c != EOF) {
                /* descarta */
            }
            printf("[AVISO] Linha %d tem mais de %d caracteres e foi ignorada.\n",
                   num_linha, MAX_PALAVRA);
            continue;
        }

        /* Remove BOM UTF-8 (Bloco de Notas), espacos e \r \n das pontas */
        char *palavra = linha;
        if (num_linha == 1 && (unsigned char)palavra[0] == 0xEF &&
            (unsigned char)palavra[1] == 0xBB && (unsigned char)palavra[2] == 0xBF) {
            palavra += 3;
        }
        while (*palavra == ' ' || *palavra == '\t') palavra++;
        tam = strlen(palavra);
        while (tam > 0 && (palavra[tam - 1] == '\n' || palavra[tam - 1] == '\r' ||
                           palavra[tam - 1] == ' ' || palavra[tam - 1] == '\t')) {
            palavra[--tam] = '\0';
        }
        if (tam == 0) continue; /* linha em branco */

        int aceita = testar_palavra(af, eh_simbolo_lambda(palavra) ? "" : palavra);
        printf("  %-20s %s\n", palavra, aceita ? "ACEITA" : "REJEITADA");
        if (aceita) aceitas++; else rejeitadas++;
    }
    fclose(arq);

    if (aceitas + rejeitadas == 0) {
        printf("Nenhuma palavra encontrada no arquivo.\n");
    } else {
        printf("Total: %d palavra(s) - %d aceita(s), %d rejeitada(s).\n",
               aceitas + rejeitadas, aceitas, rejeitadas);
    }
}
