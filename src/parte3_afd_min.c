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

/* Monta o nome "{A,B,C}" com os nomes dos estados `membros` de `af`.
 * Retorna 0 se o nome nao couber em MAX_NOME. */
static int montar_nome_conjunto(char nome[MAX_NOME], const Automato *af,
                                const int membros[], int qtd) {
    size_t tam = 0;
    nome[tam++] = '{';
    for (int i = 0; i < qtd; i++) {
        const char *estado = af->estados[membros[i]];
        size_t len = strlen(estado);
        size_t separador = (i > 0) ? 1 : 0;
        if (tam + separador + len + 2 > MAX_NOME) return 0; /* +2: '}' e '\0' */
        if (separador) nome[tam++] = ',';
        memcpy(nome + tam, estado, len);
        tam += len;
    }
    nome[tam++] = '}';
    nome[tam] = '\0';
    return 1;
}

/* Se `nome` ja existir em `af` (ou estiver vazio), troca por "<prefixo>0",
 * "<prefixo>1", ... ate achar um nome livre. */
static void garantir_nome_unico(char nome[MAX_NOME], const Automato *af, const char *prefixo) {
    for (int n = 0; nome[0] == '\0' || buscar_estado(af, nome) != -1; n++) {
        snprintf(nome, MAX_NOME, "%s%d", prefixo, n);
    }
}

/* ============================================================================
 * [FUNCIONALIDADE 3] AFN -> AFD (CONSTRUCAO DE SUBCONJUNTOS)
 * ============================================================================
 * Cada estado do AFD e um CONJUNTO de estados do AFN, guardado como uma mascara
 * de 64 bits (bit i ligado = estado i do AFN pertence ao conjunto).
 *   1. Estado inicial do AFD = conjunto dos estados iniciais do AFN.
 *   2. Para cada conjunto ainda nao processado (fila/BFS) e cada simbolo s:
 *      destino = uniao de delta(q, s) para todo q do conjunto.
 *      Se o destino for um conjunto novo, ele vira um novo estado do AFD.
 *   3. Um conjunto e FINAL se contem algum estado final do AFN.
 * So os conjuntos alcancaveis sao criados. Se o destino for o conjunto vazio,
 * a transicao nao e criada (AFD parcial).
 *
 * Tambem funciona se o AFN ainda tiver transicoes lambda ou varios iniciais:
 * cada conjunto ja inclui o fecho-lambda dos seus estados.
 *
 * Exemplo [15] -> [3]: {Q0} --a--> {Q0,Q1} --b--> {Q0,Q2} (final). */

/* Cria no AFD o estado que representa o conjunto `mascara`.
 * Retorna o indice do novo estado, ou -1 se passar de MAX_ESTADOS. */
static int criar_estado_conjunto(Automato *afd, const Automato *afn, unsigned long long mascara,
                                 unsigned long long mascaras[MAX_ESTADOS]) {
    if (afd->qtd_estados >= MAX_ESTADOS) return -1;

    int membros[MAX_ESTADOS];
    int qtd = 0;
    int final = 0;
    for (int i = 0; i < afn->qtd_estados; i++) {
        if (mascara & (1ULL << i)) {
            membros[qtd++] = i;
            if (afn->eh_final[i]) final = 1;
        }
    }

    char nome[MAX_NOME];
    if (!montar_nome_conjunto(nome, afn, membros, qtd)) {
        nome[0] = '\0'; /* nome grande demais: usa S0, S1, ... */
    }
    garantir_nome_unico(nome, afd, "S");

    int idx = adicionar_estado(afd, nome);
    if (idx == -1) return -1;
    afd->eh_final[idx] = (unsigned char)final;
    mascaras[idx] = mascara;
    return idx;
}

Automato converter_afn_para_afd(const Automato *afn) {
    static Automato afd;                              /* static: ~138 KB */
    static unsigned long long mascaras[MAX_ESTADOS];  /* conjunto de cada estado do AFD */
    unsigned long long fecho[MAX_ESTADOS];            /* fecho-lambda de cada estado do AFN */
    int n = afn->qtd_estados;

    for (int q = 0; q < n; q++) {
        int f[MAX_ESTADOS];
        calcular_fecho_lambda(afn, q, f);
        fecho[q] = 0;
        for (int i = 0; i < n; i++) {
            if (f[i]) fecho[q] |= (1ULL << i);
        }
    }

    unsigned long long inicial = 0;
    for (int i = 0; i < n; i++) {
        if (afn->eh_inicial[i]) inicial |= fecho[i];
    }
    if (inicial == 0) {
        printf("[ERRO] O automato nao tem estado inicial: nao ha o que converter.\n");
        return *afn;
    }

    inicializar_automato(&afd);
    for (int s = 0; s < afn->qtd_simbolos; s++) {
        adicionar_simbolo(&afd, afn->alfabeto[s]); /* mesmos indices de simbolo */
    }

    int ini = criar_estado_conjunto(&afd, afn, inicial, mascaras);
    afd.eh_inicial[ini] = 1;

    /* BFS: os estados sao processados na ordem em que foram criados */
    for (int k = 0; k < afd.qtd_estados; k++) {
        for (int s = 0; s < afn->qtd_simbolos; s++) {
            unsigned long long destino = 0;
            for (int u = 0; u < n; u++) {
                if (!(mascaras[k] & (1ULL << u))) continue;
                for (int v = 0; v < n; v++) {
                    if (afn->transicoes[u][s][v]) destino |= fecho[v];
                }
            }
            if (destino == 0) continue; /* conjunto vazio: sem transicao */

            int idx = -1;
            for (int j = 0; j < afd.qtd_estados; j++) {
                if (mascaras[j] == destino) {
                    idx = j;
                    break;
                }
            }
            if (idx == -1) {
                idx = criar_estado_conjunto(&afd, afn, destino, mascaras);
                if (idx == -1) {
                    printf("[ERRO] O AFD passaria de %d estados (limite do programa). "
                           "Conversao cancelada.\n", MAX_ESTADOS);
                    return *afn;
                }
            }
            afd.transicoes[k][s][idx] = 1;
        }
    }
    return afd;
}

/* ============================================================================
 * [FUNCIONALIDADE 4] MINIMIZAR AFD
 * ============================================================================
 *   1. Remove os estados INALCANCAVEIS a partir do estado inicial (BFS).
 *   2. Tabela de distincao (Myhill-Nerode):
 *      - marca todo par (final, nao final);
 *      - repete ate nao mudar: marca o par (p, q) se, para algum simbolo,
 *        os destinos de p e q formam um par ja marcado.
 *      Pares NAO marcados sao equivalentes.
 *   3. Junta cada grupo de estados equivalentes num unico estado.
 *
 * Transicoes que faltam (AFD parcial) vao para um estado de erro IMPLICITO
 * (nao final, que volta para si mesmo), usado so dentro da tabela. Ele nao
 * aparece no resultado: um AFD parcial continua parcial, e estados que so
 * levam ao erro somem junto com ele. Estados de erro que ja existiam no AFD
 * de entrada continuam no resultado.
 *
 * Nomes: um estado sozinho mantem o nome; um grupo vira "{A,C}".
 * Exemplo [16] -> [4]: {A,C} (inicial) e B (final); D some (inalcancavel). */
Automato minimizar_afd(const Automato *afd) {
    static Automato min;
    static unsigned char distintos[MAX_ESTADOS + 1][MAX_ESTADOS + 1];
    static int destino[MAX_ESTADOS + 1][MAX_SIMBOLOS];
    int final[MAX_ESTADOS + 1];
    int ordem[MAX_ESTADOS];   /* ordem[k] = estado original do k-esimo alcancavel */
    int posicao[MAX_ESTADOS]; /* posicao[estado original] = k, ou -1 */

    if (!eh_afd(afd)) {
        printf("[ERRO] A minimizacao precisa de um AFD (1 estado inicial, sem lambda e "
               "no maximo 1 destino por simbolo).\n");
        return *afd;
    }
    int ns = afd->qtd_simbolos;

    /* 1) Estados alcancaveis, em ordem de BFS a partir do inicial */
    for (int i = 0; i < afd->qtd_estados; i++) posicao[i] = -1;
    int qtd = 0;
    int inicial = obter_unico_estado_inicial(afd);
    posicao[inicial] = qtd;
    ordem[qtd++] = inicial;
    for (int k = 0; k < qtd; k++) {
        for (int s = 0; s < ns; s++) {
            for (int v = 0; v < afd->qtd_estados; v++) {
                if (afd->transicoes[ordem[k]][s][v] && posicao[v] == -1) {
                    posicao[v] = qtd;
                    ordem[qtd++] = v;
                }
            }
        }
    }

    /* Indices 0..qtd-1 = alcancaveis; indice `erro` = estado de erro implicito */
    int erro = qtd;
    int m = qtd + 1;
    for (int k = 0; k < qtd; k++) {
        final[k] = afd->eh_final[ordem[k]];
        for (int s = 0; s < ns; s++) {
            destino[k][s] = erro;
            for (int v = 0; v < afd->qtd_estados; v++) {
                if (afd->transicoes[ordem[k]][s][v]) {
                    destino[k][s] = posicao[v];
                    break;
                }
            }
        }
    }
    final[erro] = 0;
    for (int s = 0; s < ns; s++) destino[erro][s] = erro;

    /* 2) Tabela de distincao */
    memset(distintos, 0, sizeof(distintos));
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < i; j++) {
            if (final[i] != final[j]) distintos[i][j] = distintos[j][i] = 1;
        }
    }
    int mudou = 1;
    while (mudou) {
        mudou = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < i; j++) {
                if (distintos[i][j]) continue;
                for (int s = 0; s < ns; s++) {
                    if (distintos[destino[i][s]][destino[j][s]]) {
                        distintos[i][j] = distintos[j][i] = 1;
                        mudou = 1;
                        break;
                    }
                }
            }
        }
    }

    /* 3) Grupos de equivalentes (o grupo 0 e sempre o do estado inicial) */
    int grupo[MAX_ESTADOS + 1];
    int qtd_grupos = 0;
    for (int i = 0; i < m; i++) grupo[i] = -1;
    for (int i = 0; i < m; i++) {
        if (grupo[i] != -1) continue;
        for (int j = i; j < m; j++) {
            if (grupo[j] == -1 && !distintos[i][j]) grupo[j] = qtd_grupos;
        }
        qtd_grupos++;
    }

    /* O grupo do erro implicito so vira estado se tiver estados reais junto */
    int grupo_erro_tem_real = 0;
    for (int k = 0; k < qtd; k++) {
        if (grupo[k] == grupo[erro]) grupo_erro_tem_real = 1;
    }

    /* 4) Monta o AFD minimo */
    inicializar_automato(&min);
    for (int s = 0; s < ns; s++) adicionar_simbolo(&min, afd->alfabeto[s]);

    int novo[MAX_ESTADOS + 1]; /* novo[g] = indice do grupo g no AFD minimo, ou -1 */
    for (int g = 0; g < qtd_grupos; g++) {
        novo[g] = -1;
        if (g == grupo[erro] && !grupo_erro_tem_real) continue;

        int membros[MAX_ESTADOS];
        int qtd_membros = 0;
        for (int k = 0; k < qtd; k++) {
            if (grupo[k] == g) membros[qtd_membros++] = ordem[k];
        }

        char nome[MAX_NOME];
        if (qtd_membros == 1) {
            snprintf(nome, MAX_NOME, "%s", afd->estados[membros[0]]);
        } else if (!montar_nome_conjunto(nome, afd, membros, qtd_membros)) {
            nome[0] = '\0'; /* nome grande demais: usa M0, M1, ... */
        }
        garantir_nome_unico(nome, &min, "M");

        novo[g] = adicionar_estado(&min, nome);
        if (novo[g] == -1) return *afd; /* nao acontece: ha no maximo 64 grupos reais */
        min.eh_final[novo[g]] = (unsigned char)afd->eh_final[membros[0]];
    }

    min.eh_inicial[novo[grupo[0]]] = 1;
    for (int k = 0; k < qtd; k++) {
        for (int s = 0; s < ns; s++) {
            int de = novo[grupo[k]];
            int para = novo[grupo[destino[k][s]]];
            if (para != -1) min.transicoes[de][s][para] = 1;
        }
    }
    return min;
}
