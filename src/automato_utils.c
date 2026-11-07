#include "automato.h"

void inicializar_automato(Automato *af) {
    memset(af, 0, sizeof(Automato));
}

int buscar_estado(const Automato *af, const char *nome) {
    for (int i = 0; i < af->qtd_estados; i++) {
        if (strcmp(af->estados[i], nome) == 0) {
            return i;
        }
    }
    return -1;
}

int adicionar_estado(Automato *af, const char *nome) {
    int idx = buscar_estado(af, nome);
    if (idx != -1) {
        return idx;
    }
    if (af->qtd_estados >= MAX_ESTADOS) {
        fprintf(stderr, "[ERRO] Limite maximo de estados (%d) atingido!\n", MAX_ESTADOS);
        return -1;
    }
    strncpy(af->estados[af->qtd_estados], nome, MAX_NOME - 1);
    af->estados[af->qtd_estados][MAX_NOME - 1] = '\0';
    return af->qtd_estados++;
}

int eh_simbolo_lambda(const char *simbolo) {
    if (simbolo == NULL) return 0;
    return (strcmp(simbolo, "&") == 0 ||
            strcmp(simbolo, "L") == 0 ||
            strcmp(simbolo, "l") == 0 ||
            strcmp(simbolo, "lambda") == 0 ||
            strcmp(simbolo, "") == 0);
}

int buscar_simbolo(const Automato *af, const char *simbolo) {
    for (int i = 0; i < af->qtd_simbolos; i++) {
        if (strcmp(af->alfabeto[i], simbolo) == 0) {
            return i;
        }
    }
    return -1;
}

int adicionar_simbolo(Automato *af, const char *simbolo) {
    if (eh_simbolo_lambda(simbolo)) {
        return -1; /* Lambda nao entra como simbolo comum do alfabeto */
    }
    int idx = buscar_simbolo(af, simbolo);
    if (idx != -1) {
        return idx;
    }
    if (af->qtd_simbolos >= MAX_SIMBOLOS) {
        fprintf(stderr, "[ERRO] Limite maximo de simbolos (%d) atingido!\n", MAX_SIMBOLOS);
        return -1;
    }
    strncpy(af->alfabeto[af->qtd_simbolos], simbolo, MAX_NOME - 1);
    af->alfabeto[af->qtd_simbolos][MAX_NOME - 1] = '\0';
    return af->qtd_simbolos++;
}

void adicionar_transicao(Automato *af, const char *origem, const char *destino, const char *simbolo) {
    int u = adicionar_estado(af, origem);
    int v = adicionar_estado(af, destino);
    if (u == -1 || v == -1) return;

    if (eh_simbolo_lambda(simbolo)) {
        af->transicoes_lambda[u][v] = 1;
        af->possui_lambda = 1;
    } else {
        int s = adicionar_simbolo(af, simbolo);
        if (s != -1) {
            af->transicoes[u][s][v] = 1;
        }
    }
}

int contar_estados_iniciais(const Automato *af) {
    int cont = 0;
    for (int i = 0; i < af->qtd_estados; i++) {
        if (af->eh_inicial[i]) cont++;
    }
    return cont;
}

int obter_unico_estado_inicial(const Automato *af) {
    for (int i = 0; i < af->qtd_estados; i++) {
        if (af->eh_inicial[i]) return i;
    }
    return -1;
}

int eh_afd(const Automato *af) {
    if (af->possui_lambda) return 0;
    if (contar_estados_iniciais(af) != 1) return 0;

    for (int u = 0; u < af->qtd_estados; u++) {
        for (int v = 0; v < af->qtd_estados; v++) {
            if (af->transicoes_lambda[u][v]) return 0;
        }
        for (int s = 0; s < af->qtd_simbolos; s++) {
            int destinos = 0;
            for (int v = 0; v < af->qtd_estados; v++) {
                if (af->transicoes[u][s][v]) destinos++;
            }
            if (destinos > 1) return 0; /* Nao-determinismo encontrado */
        }
    }
    return 1;
}

Automato tornar_afd_total(const Automato *afd) {
    Automato total = *afd;
    int precisa_erro = 0;

    for (int u = 0; u < total.qtd_estados; u++) {
        for (int s = 0; s < total.qtd_simbolos; s++) {
            int tem_destino = 0;
            for (int v = 0; v < total.qtd_estados; v++) {
                if (total.transicoes[u][s][v]) {
                    tem_destino = 1;
                    break;
                }
            }
            if (!tem_destino) {
                precisa_erro = 1;
                break;
            }
        }
        if (precisa_erro) break;
    }

    if (!precisa_erro) {
        return total;
    }

    int q_erro = adicionar_estado(&total, "Q_ERRO");
    if (q_erro == -1) {
        return total;
    }

    for (int u = 0; u < total.qtd_estados; u++) {
        for (int s = 0; s < total.qtd_simbolos; s++) {
            int tem_destino = 0;
            for (int v = 0; v < total.qtd_estados; v++) {
                if (total.transicoes[u][s][v]) {
                    tem_destino = 1;
                    break;
                }
            }
            if (!tem_destino) {
                total.transicoes[u][s][q_erro] = 1;
            }
        }
    }
    return total;
}

void unificar_alfabetos(Automato *af1, Automato *af2) {
    /* Garante que af1 e af2 possuam exatamente os mesmos simbolos nos mesmos
     * indices `s`, remapeando a matriz de transicoes de af2 se a ordem mudar. */
    for (int s2 = 0; s2 < af2->qtd_simbolos; s2++) {
        adicionar_simbolo(af1, af2->alfabeto[s2]);
    }

    /* `static` para nao ocupar ~128 KB da pilha (a funcao nao e recursiva) */
    static unsigned char novas_trans_af2[MAX_ESTADOS][MAX_SIMBOLOS][MAX_ESTADOS];
    memset(novas_trans_af2, 0, sizeof(novas_trans_af2));

    for (int s1 = 0; s1 < af1->qtd_simbolos; s1++) {
        int s2 = buscar_simbolo(af2, af1->alfabeto[s1]);
        if (s2 != -1) {
            for (int u = 0; u < af2->qtd_estados; u++) {
                for (int v = 0; v < af2->qtd_estados; v++) {
                    novas_trans_af2[u][s1][v] = af2->transicoes[u][s2][v];
                }
            }
        }
    }

    af2->qtd_simbolos = af1->qtd_simbolos;
    for (int s = 0; s < af1->qtd_simbolos; s++) {
        strncpy(af2->alfabeto[s], af1->alfabeto[s], MAX_NOME - 1);
        af2->alfabeto[s][MAX_NOME - 1] = '\0';
    }
    memcpy(af2->transicoes, novas_trans_af2, sizeof(novas_trans_af2));
}

void imprimir_automato_terminal(const Automato *af, const char *titulo) {
    printf("\n============================================================\n");
    printf(" %s\n", titulo ? titulo : "AUTOMATO");
    printf("============================================================\n");

    printf("Alfabeto (%d): { ", af->qtd_simbolos);
    for (int s = 0; s < af->qtd_simbolos; s++) {
        printf("\"%s\"%s", af->alfabeto[s], (s + 1 < af->qtd_simbolos) ? ", " : "");
    }
    printf(" }\n");

    printf("Estados (%d):  { ", af->qtd_estados);
    for (int i = 0; i < af->qtd_estados; i++) {
        printf("\"%s\"%s", af->estados[i], (i + 1 < af->qtd_estados) ? ", " : "");
    }
    printf(" }\n");

    printf("Iniciais:     { ");
    int primeiro = 1;
    for (int i = 0; i < af->qtd_estados; i++) {
        if (af->eh_inicial[i]) {
            printf("%s\"%s\"", primeiro ? "" : ", ", af->estados[i]);
            primeiro = 0;
        }
    }
    printf(" }\n");

    printf("Finais:       { ");
    primeiro = 1;
    for (int i = 0; i < af->qtd_estados; i++) {
        if (af->eh_final[i]) {
            printf("%s\"%s\"", primeiro ? "" : ", ", af->estados[i]);
            primeiro = 0;
        }
    }
    printf(" }\n");

    printf("Transicoes:\n");
    for (int u = 0; u < af->qtd_estados; u++) {
        for (int s = 0; s < af->qtd_simbolos; s++) {
            for (int v = 0; v < af->qtd_estados; v++) {
                if (af->transicoes[u][s][v]) {
                    printf("  [\"%s\", \"%s\", \"%s\"]\n",
                           af->estados[u], af->estados[v], af->alfabeto[s]);
                }
            }
        }
        for (int v = 0; v < af->qtd_estados; v++) {
            if (af->transicoes_lambda[u][v]) {
                printf("  [\"%s\", \"%s\", \"%s\"]\n",
                       af->estados[u], af->estados[v], SIMBOLO_LAMBDA);
            }
        }
    }
    printf("============================================================\n");
}

void carregar_exemplo_padrao(ArquivoAutomatos *dados) {
    /* Carrega na memoria o exemplo exato do quadro (AFN-Lambda) como "automato 1"
     * e um AFD como "automato 2". Ideal para testar a Parte 2 (itens 2 e 5)!
     *
     * Linguagem do automato 1: (a|b)* a (b | vazio)  -> termina em "a" ou em "ab".
     *
     * RESULTADO ESPERADO do Item 2 (AFN sem lambda):
     *   Fechos: F(Q0)={Q0}, F(Q1)={Q1,Q2}, F(Q2)={Q2}
     *   Finais: Q1 e Q2  (Q1 vira final porque Q2 esta no fecho dele)
     *   Transicoes: Q0-a->Q0, Q0-a->Q1, Q0-a->Q2, Q0-b->Q0, Q1-b->Q2
     *
     * RESULTADO ESPERADO do Item 5 com exemplos/palavras/palavras_quadro.txt:
     *   a=ACEITA  ab=ACEITA  aab=ACEITA  bba=ACEITA  b=REJEITADA  abab=ACEITA
     *   (e tambem: ""=REJEITADA, "abb"=REJEITADA) */
    inicializar_automato(&dados->automato1);
    inicializar_automato(&dados->automato2);
    dados->tem_automato2 = 1;

    /* --- Automato 1 (Exemplo do Quadro - AFN-Lambda) --- */
    Automato *a1 = &dados->automato1;
    adicionar_simbolo(a1, "a");
    adicionar_simbolo(a1, "b");
    int q0 = adicionar_estado(a1, "Q0");
    adicionar_estado(a1, "Q1");
    int q2 = adicionar_estado(a1, "Q2");
    a1->eh_inicial[q0] = 1;
    a1->eh_final[q2] = 1;

    adicionar_transicao(a1, "Q0", "Q0", "a");
    adicionar_transicao(a1, "Q0", "Q0", "b");
    adicionar_transicao(a1, "Q0", "Q1", "a");
    adicionar_transicao(a1, "Q1", "Q2", "b");
    adicionar_transicao(a1, "Q1", "Q2", "&");

    /* --- Automato 2 (AFD que aceita palavras terminadas em 'a') --- */
    Automato *a2 = &dados->automato2;
    adicionar_simbolo(a2, "a");
    adicionar_simbolo(a2, "b");
    int p0 = adicionar_estado(a2, "P0");
    int p1 = adicionar_estado(a2, "P1");
    a2->eh_inicial[p0] = 1;
    a2->eh_final[p1] = 1;

    adicionar_transicao(a2, "P0", "P1", "a");
    adicionar_transicao(a2, "P0", "P0", "b");
    adicionar_transicao(a2, "P1", "P1", "a");
    adicionar_transicao(a2, "P1", "P0", "b");
}

void carregar_exemplo_2_afds(ArquivoAutomatos *dados) {
    /* Carrega na memoria DOIS AFDs validos para que a Parte 3 (Minimizacao)
     * e a Parte 4 (Uniao, Interseccao, Subtracao e Complemento) possam testar
     * diretamente sem depender das Partes 1 e 2! */
    inicializar_automato(&dados->automato1);
    inicializar_automato(&dados->automato2);
    dados->tem_automato2 = 1;

    /* --- Automato 1 (AFD: aceita palavras que terminam com 'a') --- */
    Automato *a1 = &dados->automato1;
    adicionar_simbolo(a1, "a");
    adicionar_simbolo(a1, "b");
    int q0 = adicionar_estado(a1, "Q0");
    int q1 = adicionar_estado(a1, "Q1");
    a1->eh_inicial[q0] = 1;
    a1->eh_final[q1] = 1;

    adicionar_transicao(a1, "Q0", "Q1", "a");
    adicionar_transicao(a1, "Q0", "Q0", "b");
    adicionar_transicao(a1, "Q1", "Q1", "a");
    adicionar_transicao(a1, "Q1", "Q0", "b");

    /* --- Automato 2 (AFD: aceita palavras que terminam com 'b') --- */
    Automato *a2 = &dados->automato2;
    adicionar_simbolo(a2, "a");
    adicionar_simbolo(a2, "b");
    int p0 = adicionar_estado(a2, "P0");
    int p1 = adicionar_estado(a2, "P1");
    a2->eh_inicial[p0] = 1;
    a2->eh_final[p1] = 1;

    adicionar_transicao(a2, "P0", "P0", "a");
    adicionar_transicao(a2, "P0", "P1", "b");
    adicionar_transicao(a2, "P1", "P0", "a");
    adicionar_transicao(a2, "P1", "P1", "b");
}

void carregar_exemplo_multiplos_iniciais(ArquivoAutomatos *dados) {
    /* AFN com 2 estados iniciais (igual a exemplos/exemplo_multiplos_iniciais.txt).
     * Para a Parte 2 testar o Item 1 SEM depender do parser da Parte 1.
     *
     * RESULTADO ESPERADO do Item 1: um novo estado inicial (ex: "Q_INI") com
     * transicoes lambda para Q0 e Q1, e Q0/Q1 deixam de ser iniciais. */
    inicializar_automato(&dados->automato1);
    inicializar_automato(&dados->automato2);
    dados->tem_automato2 = 0;

    Automato *a1 = &dados->automato1;
    adicionar_simbolo(a1, "a");
    adicionar_simbolo(a1, "b");
    int q0 = adicionar_estado(a1, "Q0");
    int q1 = adicionar_estado(a1, "Q1");
    int q2 = adicionar_estado(a1, "Q2");
    a1->eh_inicial[q0] = 1;
    a1->eh_inicial[q1] = 1;
    a1->eh_final[q2] = 1;

    adicionar_transicao(a1, "Q0", "Q1", "a");
    adicionar_transicao(a1, "Q1", "Q2", "b");
    adicionar_transicao(a1, "Q1", "Q2", "&");
}

void carregar_exemplo_afn_sem_lambda(ArquivoAutomatos *dados) {
    /* AFN SEM lambda que aceita palavras terminadas em "ab".
     * Para a Parte 3 testar o Item 3 SEM depender da Parte 2 (o main so chama a
     * conversao AFN-Lambda -> AFN se houver lambda, e aqui nao ha).
     *
     * RESULTADO ESPERADO do Item 3 (AFD com 3 estados alcancaveis):
     *   {Q0}    --a--> {Q0,Q1}   --b--> {Q0}
     *   {Q0,Q1} --a--> {Q0,Q1}   --b--> {Q0,Q2}  (FINAL)
     *   {Q0,Q2} --a--> {Q0,Q1}   --b--> {Q0}
     * Aceita: "ab", "aab", "bab", "abab"   Rejeita: "", "a", "b", "ba", "aba" */
    inicializar_automato(&dados->automato1);
    inicializar_automato(&dados->automato2);
    dados->tem_automato2 = 0;

    Automato *a1 = &dados->automato1;
    adicionar_simbolo(a1, "a");
    adicionar_simbolo(a1, "b");
    int q0 = adicionar_estado(a1, "Q0");
    adicionar_estado(a1, "Q1");
    int q2 = adicionar_estado(a1, "Q2");
    a1->eh_inicial[q0] = 1;
    a1->eh_final[q2] = 1;

    adicionar_transicao(a1, "Q0", "Q0", "a");
    adicionar_transicao(a1, "Q0", "Q0", "b");
    adicionar_transicao(a1, "Q0", "Q1", "a");
    adicionar_transicao(a1, "Q1", "Q2", "b");
}

void carregar_exemplo_afd_nao_minimo(ArquivoAutomatos *dados) {
    /* AFD NAO minimo que aceita palavras terminadas em 'a'.
     * Para a Parte 3 testar o Item 4 (os AFDs da opcao 12 ja sao minimos!).
     *   - A e C sao EQUIVALENTES (ambos nao finais e com as mesmas transicoes).
     *   - D e INALCANCAVEL (ninguem chega nele).
     *
     * RESULTADO ESPERADO do Item 4: AFD com apenas 2 estados:
     *   {A,C} (inicial) --a--> {B}     --b--> {A,C}
     *   {B}   (FINAL)   --a--> {B}     --b--> {A,C} */
    inicializar_automato(&dados->automato1);
    inicializar_automato(&dados->automato2);
    dados->tem_automato2 = 0;

    Automato *a1 = &dados->automato1;
    adicionar_simbolo(a1, "a");
    adicionar_simbolo(a1, "b");
    int a = adicionar_estado(a1, "A");
    int b = adicionar_estado(a1, "B");
    adicionar_estado(a1, "C");
    adicionar_estado(a1, "D");
    a1->eh_inicial[a] = 1;
    a1->eh_final[b] = 1;

    adicionar_transicao(a1, "A", "B", "a");
    adicionar_transicao(a1, "A", "C", "b");
    adicionar_transicao(a1, "B", "B", "a");
    adicionar_transicao(a1, "B", "C", "b");
    adicionar_transicao(a1, "C", "B", "a");
    adicionar_transicao(a1, "C", "C", "b");
    adicionar_transicao(a1, "D", "D", "a");
    adicionar_transicao(a1, "D", "A", "b");
}
