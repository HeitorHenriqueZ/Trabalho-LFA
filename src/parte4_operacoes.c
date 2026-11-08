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
 *
 * O main ja converte os dois automatos para AFD antes de chamar estas funcoes
 * (garantir_afd), entao aqui a entrada sempre e um AFD.
 * ============================================================================ */

#include "automato.h"

/* ============================================================================
 * [FUNCIONALIDADES 6, 7 E 8] PRODUTO CARTESIANO
 * ============================================================================
 * Uniao, interseccao e subtracao usam o MESMO algoritmo:
 *   - cada estado do resultado e um par (p, q): p do automato 1, q do automato 2;
 *   - o par inicial e (inicial 1, inicial 2);
 *   - lendo o simbolo s, o par (p, q) vai para (delta1(p, s), delta2(q, s));
 *   - so os pares alcancaveis a partir do inicial sao criados (BFS).
 * Muda so a regra que define os pares FINAIS:
 *   - Uniao (6):       p final  OU  q final
 *   - Interseccao (7): p final  E   q final
 *   - Subtracao (8):   p final  E   q NAO final
 *
 * Alfabetos diferentes: o resultado usa a uniao dos dois alfabetos.
 * Transicao que falta (AFD parcial, ou simbolo que so o outro automato tem):
 * vai para um estado de erro IMPLICITO, que nao e final e nao sai mais de si
 * mesmo. No nome do par ele aparece como "ERRO", ex: "(Q1,ERRO)".
 * Pares que nunca podem chegar a um final (ex: na interseccao, qualquer par
 * com ERRO) nao sao criados: o resultado pode ficar parcial, o que e permitido.
 *
 * Exemplo [12] (automato 1 = termina em 'a', automato 2 = termina em 'b'):
 *   uniao -> 3 estados, finais (Q1,P0) e (Q0,P1). */

typedef enum { OP_UNIAO, OP_INTERSECCAO, OP_SUBTRACAO } Operacao;

static int par_eh_final(Operacao op, int final1, int final2) {
    switch (op) {
        case OP_UNIAO:       return final1 || final2;
        case OP_INTERSECCAO: return final1 && final2;
        default:             return final1 && !final2; /* OP_SUBTRACAO */
    }
}

/* 1 se, a partir do par, nunca da para chegar a um par final.
 * erro1/erro2 = 1 se aquele lado ja esta no estado de erro implicito. */
static int par_morto(Operacao op, int erro1, int erro2) {
    switch (op) {
        case OP_UNIAO:       return erro1 && erro2;
        case OP_INTERSECCAO: return erro1 || erro2;
        default:             return erro1;            /* OP_SUBTRACAO */
    }
}

/* Destino do estado `p` com o simbolo `s`. O indice `af->qtd_estados`
 * representa o estado de erro implicito. */
static int destino_afd(const Automato *af, int p, int s) {
    int erro = af->qtd_estados;
    if (p == erro) return erro;
    for (int v = 0; v < af->qtd_estados; v++) {
        if (af->transicoes[p][s][v]) return v;
    }
    return erro;
}

/* Cria no resultado `r` o estado do par (p, q). Retorna o indice ou -1 se
 * passar de MAX_ESTADOS. */
static int criar_par(Automato *r, const Automato *a1, const Automato *a2, int p, int q,
                     Operacao op, int par1[MAX_ESTADOS], int par2[MAX_ESTADOS]) {
    if (r->qtd_estados >= MAX_ESTADOS) return -1;

    int erro1 = (p == a1->qtd_estados);
    int erro2 = (q == a2->qtd_estados);
    char nome[MAX_NOME];
    int tam = snprintf(nome, MAX_NOME, "(%s,%s)",
                       erro1 ? "ERRO" : a1->estados[p],
                       erro2 ? "ERRO" : a2->estados[q]);
    /* Nome grande demais ou repetido: usa P0, P1, ... */
    for (int n = 0; tam < 0 || tam >= MAX_NOME || buscar_estado(r, nome) != -1; n++) {
        tam = snprintf(nome, MAX_NOME, "P%d", n);
    }

    int idx = adicionar_estado(r, nome);
    if (idx == -1) return -1;
    int final1 = erro1 ? 0 : a1->eh_final[p];
    int final2 = erro2 ? 0 : a2->eh_final[q];
    r->eh_final[idx] = (unsigned char)par_eh_final(op, final1, final2);
    par1[idx] = p;
    par2[idx] = q;
    return idx;
}

static Automato produto_afd(const Automato *afd1, const Automato *afd2, Operacao op,
                            const char *nome_operacao) {
    static Automato a1, a2, r;                               /* static: ~138 KB cada */
    static int id_par[MAX_ESTADOS + 1][MAX_ESTADOS + 1];     /* id_par[p][q] = estado do par */
    int par1[MAX_ESTADOS], par2[MAX_ESTADOS];                /* par de cada estado criado */

    if (!eh_afd(afd1) || !eh_afd(afd2)) {
        printf("[ERRO] A %s precisa de dois AFDs.\n", nome_operacao);
        return *afd1;
    }

    /* Mesmos simbolos nos mesmos indices nos dois automatos */
    a1 = *afd1;
    a2 = *afd2;
    unificar_alfabetos(&a1, &a2);

    inicializar_automato(&r);
    for (int s = 0; s < a1.qtd_simbolos; s++) {
        adicionar_simbolo(&r, a1.alfabeto[s]);
    }
    for (int p = 0; p <= a1.qtd_estados; p++) {
        for (int q = 0; q <= a2.qtd_estados; q++) id_par[p][q] = -1;
    }

    int p0 = obter_unico_estado_inicial(&a1);
    int q0 = obter_unico_estado_inicial(&a2);
    id_par[p0][q0] = criar_par(&r, &a1, &a2, p0, q0, op, par1, par2);
    r.eh_inicial[id_par[p0][q0]] = 1;

    /* BFS: os pares sao processados na ordem em que foram criados */
    for (int k = 0; k < r.qtd_estados; k++) {
        for (int s = 0; s < r.qtd_simbolos; s++) {
            int d1 = destino_afd(&a1, par1[k], s);
            int d2 = destino_afd(&a2, par2[k], s);
            if (par_morto(op, d1 == a1.qtd_estados, d2 == a2.qtd_estados)) continue;

            if (id_par[d1][d2] == -1) {
                id_par[d1][d2] = criar_par(&r, &a1, &a2, d1, d2, op, par1, par2);
                if (id_par[d1][d2] == -1) {
                    printf("[ERRO] O resultado da %s passaria de %d estados (limite do programa). "
                           "Operacao cancelada.\n", nome_operacao, MAX_ESTADOS);
                    return *afd1;
                }
            }
            r.transicoes[k][s][id_par[d1][d2]] = 1;
        }
    }
    return r;
}

Automato uniao_afd(const Automato *afd1, const Automato *afd2) {
    return produto_afd(afd1, afd2, OP_UNIAO, "uniao");
}

Automato interseccao_afd(const Automato *afd1, const Automato *afd2) {
    return produto_afd(afd1, afd2, OP_INTERSECCAO, "interseccao");
}

Automato subtracao_afd(const Automato *afd1, const Automato *afd2) {
    return produto_afd(afd1, afd2, OP_SUBTRACAO, "subtracao");
}

/* ============================================================================
 * [FUNCIONALIDADE 9] COMPLEMENTO
 * ============================================================================
 *   1. Completa o AFD: toda transicao que falta vai para um estado de erro
 *      (so e criado se faltar alguma transicao).
 *   2. Inverte os estados finais: final vira nao final e vice-versa.
 * O estado de erro vira FINAL no complemento: as palavras que o AFD original
 * "travava" passam a ser aceitas. O complemento e em relacao ao alfabeto do
 * automato (palavras com simbolos fora dele continuam rejeitadas).
 *
 * O estado de erro recebe um nome que ainda nao existe no automato ("Q_ERRO",
 * "Q_ERRO1", ...) e, se nao houver espaco para ele (MAX_ESTADOS), o
 * complemento e cancelado com um aviso.
 *
 * Exemplo [12] -> [9]: 2 estados, so Q0 final (aceita o que NAO termina em 'a'). */
Automato complemento_afd(const Automato *afd) {
    static Automato comp;

    if (!eh_afd(afd)) {
        printf("[ERRO] O complemento precisa de um AFD.\n");
        return *afd;
    }
    comp = *afd;

    int falta_transicao = 0;
    for (int p = 0; p < comp.qtd_estados && !falta_transicao; p++) {
        for (int s = 0; s < comp.qtd_simbolos; s++) {
            if (destino_afd(&comp, p, s) == comp.qtd_estados) {
                falta_transicao = 1;
                break;
            }
        }
    }

    if (falta_transicao) {
        if (comp.qtd_estados >= MAX_ESTADOS) {
            printf("[ERRO] Nao ha espaco para o estado de erro (limite de %d estados). "
                   "Complemento cancelado.\n", MAX_ESTADOS);
            return *afd;
        }
        char nome[MAX_NOME];
        strcpy(nome, "Q_ERRO");
        for (int n = 1; buscar_estado(&comp, nome) != -1; n++) {
            snprintf(nome, MAX_NOME, "Q_ERRO%d", n);
        }
        int erro = adicionar_estado(&comp, nome);
        for (int p = 0; p < comp.qtd_estados; p++) {
            for (int s = 0; s < comp.qtd_simbolos; s++) {
                int tem_destino = 0;
                for (int v = 0; v < comp.qtd_estados; v++) {
                    if (comp.transicoes[p][s][v]) {
                        tem_destino = 1;
                        break;
                    }
                }
                if (!tem_destino) comp.transicoes[p][s][erro] = 1;
            }
        }
    }

    for (int i = 0; i < comp.qtd_estados; i++) {
        comp.eh_final[i] = (unsigned char)!comp.eh_final[i];
    }
    return comp;
}
