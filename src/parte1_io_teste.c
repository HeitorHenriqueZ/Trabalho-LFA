/* ============================================================================
 * PARTE 1: PARSER DO ARQUIVO DE ENTRADA E EXPORTACAO DE AUTOMATOS (10)
 * ============================================================================
 * Arquivo exclusivo do Integrante 1.
 *
 * Responsabilidades:
 *   - Ler o arquivo de entrada no formato do quadro ("automato 1" e "automato 2")
 *   - [Funcionalidade 10] Exportar um Automato no formato do quadro
 *
 * Formato do quadro (foto em docs/formato_entrada_quadro.jpeg):
 *
 * {
 *   "automato 1": {
 *     "alfabeto": {"a", "b"},
 *     "estados": {"Q0", "Q1", "Q2"},
 *     "estados-finais": {"Q2"},
 *     "estados-iniciais": {"Q0"},
 *     "transicoes": [
 *       ["Q0", "Q0", "a"],
 *       ["Q1", "Q2", "&"]
 *     ]
 *   },
 *   "automato 2": { ... }   <- opcional
 * }
 *
 * O parser e tolerante a pequenas variacoes de escrita:
 *   - chaves comparadas ignorando espaco, hifen, underline, maiusculas e acentos
 *     ("automato 1" / "automato1" / "Autômato 1", "estados-finais" / "estados finais",
 *      "estados-iniciais" / "estado-inicial"...);
 *   - listas com `{ }` (quadro) ou `[ ]` (JSON padrao), ou valor unico sem lista
 *     (ex: `"estado-inicial": "q0"`); `:` faltando; virgula sobrando ou faltando;
 *   - "automato 2" dentro do mesmo objeto ou num segundo objeto separado;
 *   - nomes sem aspas (ex: {a, b}); arquivo salvo com BOM UTF-8.
 * As chaves de cada automato podem vir em qualquer ordem: o alfabeto e sempre
 * processado primeiro, depois os estados, os iniciais/finais e as transicoes.
 * ============================================================================ */

#include "automato.h"
#include <ctype.h>
#include <stdarg.h>

/* ============================================================================
 * TOKENIZADOR
 * ============================================================================
 * Transforma o texto do arquivo numa lista de tokens. Virgulas e espacos sao
 * descartados (por isso virgula sobrando ou faltando nao atrapalha). */

typedef enum { TK_TEXTO, TK_ABRE, TK_FECHA, TK_DOIS_PONTOS } TipoToken;

typedef struct {
    TipoToken tipo;
    const char *texto; /* so para TK_TEXTO (string ja sem aspas) */
    int linha;         /* linha do arquivo, para as mensagens de erro */
} Token;

typedef struct {
    Token *v;
    int qtd;
    int cap;
} ListaTokens;

static void aviso(const char *formato, ...) {
    va_list args;
    va_start(args, formato);
    printf("[AVISO] ");
    vprintf(formato, args);
    printf("\n");
    va_end(args);
}

static int adicionar_token(ListaTokens *l, TipoToken tipo, const char *texto, int linha) {
    if (l->qtd == l->cap) {
        int nova_cap = l->cap ? l->cap * 2 : 256;
        Token *novo = realloc(l->v, (size_t)nova_cap * sizeof(Token));
        if (novo == NULL) {
            printf("[ERRO] Memoria insuficiente para ler o arquivo.\n");
            return 0;
        }
        l->v = novo;
        l->cap = nova_cap;
    }
    l->v[l->qtd].tipo = tipo;
    l->v[l->qtd].texto = texto;
    l->v[l->qtd].linha = linha;
    l->qtd++;
    return 1;
}

/* `textos` precisa ter espaco para todo o conteudo + 1 '\0' por token
 * (2 * tamanho + 2 bytes e sempre suficiente). Retorna 1 se deu certo. */
static int tokenizar(const char *buf, char *textos, ListaTokens *l) {
    const char *p = buf;
    char *dst = textos;
    int linha = 1;
    int profundidade = 0;

    /* Pula o BOM UTF-8 */
    if ((unsigned char)p[0] == 0xEF && (unsigned char)p[1] == 0xBB && (unsigned char)p[2] == 0xBF) {
        p += 3;
    }

    while (*p) {
        char c = *p;
        if (c == '\n') {
            linha++;
            p++;
        } else if (isspace((unsigned char)c) || c == ',') {
            p++;
        } else if (c == '{' || c == '[') {
            if (!adicionar_token(l, TK_ABRE, NULL, linha)) return 0;
            profundidade++;
            p++;
        } else if (c == '}' || c == ']') {
            if (!adicionar_token(l, TK_FECHA, NULL, linha)) return 0;
            profundidade--;
            p++;
        } else if (c == ':') {
            if (!adicionar_token(l, TK_DOIS_PONTOS, NULL, linha)) return 0;
            p++;
        } else if (c == '"') {
            /* Texto entre aspas (aceita \" e \\ dentro). Um nome nunca passa de
             * uma linha: se a linha acabar antes de fechar, falta uma aspa. */
            char *inicio = dst;
            p++;
            while (*p && *p != '"' && *p != '\n') {
                if (*p == '\\' && p[1] != '\0' && p[1] != '\n') p++;
                *dst++ = *p++;
            }
            if (*p != '"') {
                printf("[ERRO] Aspas sem fechar na linha %d (confira se falta alguma aspa nessa linha).\n", linha);
                return 0;
            }
            p++;
            *dst++ = '\0';
            if (!adicionar_token(l, TK_TEXTO, inicio, linha)) return 0;
        } else {
            /* Palavra sem aspas (ex: {a, b} ou [Q0, Q1, a]) */
            char *inicio = dst;
            while (*p && !isspace((unsigned char)*p) && strchr("{}[]:,\"", *p) == NULL) {
                *dst++ = *p++;
            }
            *dst++ = '\0';
            if (!adicionar_token(l, TK_TEXTO, inicio, linha)) return 0;
        }
    }

    if (profundidade != 0) {
        aviso("As chaves/colchetes do arquivo nao estao balanceados (sobram %d %s). "
              "Tentando ler mesmo assim.",
              profundidade > 0 ? profundidade : -profundidade,
              profundidade > 0 ? "abertos" : "fechados");
    }
    return 1;
}

/* Indice do token que fecha o grupo aberto em `abre` (ou l->qtd se nunca fechar) */
static int fim_do_grupo(const ListaTokens *l, int abre) {
    int prof = 0;
    for (int i = abre; i < l->qtd; i++) {
        if (l->v[i].tipo == TK_ABRE) {
            prof++;
        } else if (l->v[i].tipo == TK_FECHA) {
            prof--;
            if (prof == 0) return i;
        }
    }
    return l->qtd;
}

/* ============================================================================
 * IDENTIFICACAO DAS CHAVES
 * ============================================================================ */

/* Converte uma letra acentuada Latin-1 (0xC0-0xFF) para a letra sem acento,
 * ou 0 se nao for uma vogal acentuada / cedilha. */
static char sem_acento(unsigned char c) {
    c |= 0x20; /* maiuscula -> minuscula no Latin-1 */
    if (c >= 0xE0 && c <= 0xE5) return 'a';
    if (c == 0xE7) return 'c';
    if (c >= 0xE8 && c <= 0xEB) return 'e';
    if (c >= 0xEC && c <= 0xEF) return 'i';
    if (c >= 0xF2 && c <= 0xF6) return 'o';
    if (c >= 0xF9 && c <= 0xFC) return 'u';
    return 0;
}

/* "Estados-Finais" -> "estadosfinais", "Autômato 1" -> "automato1"
 * (mantem so letras e digitos, em minusculo e sem acento; aceita UTF-8 e Latin-1) */
static void normalizar_chave(const char *s, char *saida, size_t tam) {
    size_t k = 0;
    for (const unsigned char *p = (const unsigned char *)s; *p && k + 1 < tam; p++) {
        unsigned char c = *p;
        if (c == 0xC3 && p[1] >= 0x80) { /* letra acentuada em UTF-8 -> Latin-1 */
            c = (unsigned char)(p[1] + 0x40);
            p++;
        }
        if (c >= 0xC0) {
            char base = sem_acento(c);
            if (base) saida[k++] = base;
        } else if (c < 0x80 && isalnum(c)) {
            saida[k++] = (char)tolower(c);
        }
    }
    saida[k] = '\0';
}

/* Retorna 1 para "automato 1" (ou so "automato"), 2 para "automato 2", 0 se nao for */
static int numero_do_automato(const char *texto) {
    char n[MAX_NOME];
    normalizar_chave(texto, n, sizeof(n));
    if (strcmp(n, "automato1") == 0 || strcmp(n, "automato") == 0) return 1;
    if (strcmp(n, "automato2") == 0) return 2;
    return 0;
}

typedef enum {
    CH_DESCONHECIDA = -1,
    CH_ALFABETO = 0,
    CH_ESTADOS,
    CH_INICIAIS,
    CH_FINAIS,
    CH_TRANSICOES,
    QTD_CHAVES
} Chave;

static const char *NOME_CHAVE[QTD_CHAVES] = {
    "alfabeto", "estados", "estados-iniciais", "estados-finais", "transicoes"
};

static Chave classificar_chave(const char *texto) {
    char n[MAX_NOME];
    normalizar_chave(texto, n, sizeof(n));
    if (strcmp(n, "alfabeto") == 0) return CH_ALFABETO;
    if (strstr(n, "fina") != NULL) return CH_FINAIS;     /* estados-finais, estado final */
    if (strstr(n, "inici") != NULL) return CH_INICIAIS;  /* estados-iniciais, estado inicial */
    if (strcmp(n, "estados") == 0 || strcmp(n, "estado") == 0) return CH_ESTADOS;
    if (strncmp(n, "transi", 6) == 0) return CH_TRANSICOES; /* transicoes, transições */
    return CH_DESCONHECIDA;
}

/* ============================================================================
 * LEITURA DE UM AUTOMATO
 * ============================================================================ */

/* Marca os estados listados no grupo [ini, fim] como iniciais ou finais. */
static void marcar_estados(const ListaTokens *l, int ini, int fim, Automato *af,
                           unsigned char *marcas, const char *nome_lista,
                           int tem_lista_estados, const char *nome_af) {
    for (int i = ini + 1; i < fim; i++) {
        if (l->v[i].tipo != TK_TEXTO) continue;
        const char *nome = l->v[i].texto;
        int idx = buscar_estado(af, nome);
        if (idx == -1) {
            if (tem_lista_estados) {
                aviso("%s: estado \"%s\" em \"%s\" (linha %d) nao esta em \"estados\"; foi adicionado.",
                      nome_af, nome, nome_lista, l->v[i].linha);
            }
            idx = adicionar_estado(af, nome);
        }
        if (idx != -1) marcas[idx] = 1;
    }
}

/* Le as transicoes do grupo [ini, fim]: cada item e um grupo com 3 textos
 * ["origem", "destino", "simbolo"]. */
static void ler_transicoes(const ListaTokens *l, int ini, int fim, Automato *af,
                           int tem_lista_estados, int tem_alfabeto, const char *nome_af) {
    int i = ini + 1;
    while (i < fim) {
        const Token *t = &l->v[i];
        if (t->tipo == TK_ABRE) {
            int f = fim_do_grupo(l, i);
            if (f > fim) f = fim;

            const char *itens[3];
            int qtd = 0;
            for (int k = i + 1; k < f; k++) {
                if (l->v[k].tipo == TK_TEXTO) {
                    if (qtd < 3) itens[qtd] = l->v[k].texto;
                    qtd++;
                }
            }

            if (qtd != 3) {
                aviso("%s: transicao na linha %d tem %d item(ns), o esperado e 3 "
                      "[\"origem\", \"destino\", \"simbolo\"]; foi ignorada.",
                      nome_af, t->linha, qtd);
            } else {
                if (tem_lista_estados) {
                    for (int k = 0; k < 2; k++) {
                        if (buscar_estado(af, itens[k]) == -1) {
                            aviso("%s: estado \"%s\" da transicao na linha %d nao esta em \"estados\"; foi adicionado.",
                                  nome_af, itens[k], t->linha);
                        }
                    }
                }
                if (tem_alfabeto && !eh_simbolo_lambda(itens[2]) && buscar_simbolo(af, itens[2]) == -1) {
                    aviso("%s: simbolo \"%s\" da transicao na linha %d nao esta no \"alfabeto\"; foi adicionado.",
                          nome_af, itens[2], t->linha);
                }
                adicionar_transicao(af, itens[0], itens[1], itens[2]);
            }
            i = f + 1;
        } else {
            if (t->tipo == TK_TEXTO) {
                aviso("%s: \"%s\" (linha %d) esta fora de uma transicao [\"origem\", \"destino\", \"simbolo\"]; foi ignorado.",
                      nome_af, t->texto, t->linha);
            }
            i++;
        }
    }
}

/* Le o corpo do automato que vai do token `abre` ('{') ate `fecha` ('}'). */
static void ler_automato(const ListaTokens *l, int abre, int fecha, Automato *af, const char *nome_af) {
    int ini_valor[QTD_CHAVES];
    int fim_valor[QTD_CHAVES];
    for (int c = 0; c < QTD_CHAVES; c++) {
        ini_valor[c] = -1;
        fim_valor[c] = -1;
    }

    /* 1) Localiza o valor de cada chave (em qualquer ordem) */
    int i = abre + 1;
    while (i < fecha) {
        const Token *t = &l->v[i];
        if (t->tipo == TK_TEXTO) {
            Chave c = classificar_chave(t->texto);
            int j = i + 1;
            int tem_dois_pontos = (j < fecha && l->v[j].tipo == TK_DOIS_PONTOS);
            if (tem_dois_pontos) j++;
            if (j < fecha && l->v[j].tipo == TK_ABRE) {
                int f = fim_do_grupo(l, j);
                if (f > fecha) f = fecha;
                if (c == CH_DESCONHECIDA) {
                    aviso("%s: chave desconhecida \"%s\" (linha %d) foi ignorada.", nome_af, t->texto, t->linha);
                } else if (ini_valor[c] != -1) {
                    aviso("%s: chave \"%s\" repetida (linha %d); vale a primeira.", nome_af, t->texto, t->linha);
                } else {
                    ini_valor[c] = j;
                    fim_valor[c] = f;
                }
                i = f + 1;
                continue;
            }
            /* Valor unico sem colchetes/chaves, ex: "estado-inicial": "q0" */
            if (j < fecha && l->v[j].tipo == TK_TEXTO &&
                (j + 1 >= fecha || (l->v[j + 1].tipo != TK_DOIS_PONTOS && l->v[j + 1].tipo != TK_ABRE)) &&
                ((c != CH_DESCONHECIDA && c != CH_TRANSICOES) || tem_dois_pontos)) {
                if (c == CH_DESCONHECIDA) {
                    aviso("%s: chave desconhecida \"%s\" (linha %d) foi ignorada.", nome_af, t->texto, t->linha);
                } else if (c == CH_TRANSICOES) {
                    aviso("%s: \"%s\" (linha %d) nao e seguido de uma lista; foi ignorado.", nome_af, t->texto, t->linha);
                } else if (ini_valor[c] != -1) {
                    aviso("%s: chave \"%s\" repetida (linha %d); vale a primeira.", nome_af, t->texto, t->linha);
                } else {
                    ini_valor[c] = j - 1;
                    fim_valor[c] = j + 1;
                }
                i = j + 1;
                continue;
            }
            aviso("%s: \"%s\" (linha %d) nao e seguido de uma lista; foi ignorado.", nome_af, t->texto, t->linha);
        } else if (t->tipo == TK_ABRE) {
            int f = fim_do_grupo(l, i);
            aviso("%s: lista sem nome na linha %d foi ignorada.", nome_af, t->linha);
            i = (f > fecha ? fecha : f) + 1;
            continue;
        }
        i++;
    }

    int tem_alfabeto = (ini_valor[CH_ALFABETO] != -1);
    int tem_estados = (ini_valor[CH_ESTADOS] != -1);

    /* 2) Alfabeto primeiro */
    if (tem_alfabeto) {
        for (int k = ini_valor[CH_ALFABETO] + 1; k < fim_valor[CH_ALFABETO]; k++) {
            if (l->v[k].tipo != TK_TEXTO) continue;
            if (eh_simbolo_lambda(l->v[k].texto)) {
                aviso("%s: \"%s\" no alfabeto (linha %d) representa lambda e nao entra no alfabeto.",
                      nome_af, l->v[k].texto, l->v[k].linha);
                continue;
            }
            adicionar_simbolo(af, l->v[k].texto);
        }
    } else {
        aviso("%s: chave \"alfabeto\" nao encontrada; o alfabeto sera formado pelos simbolos das transicoes.", nome_af);
    }

    /* 3) Estados (inclusive os que nao aparecem em nenhuma transicao) */
    if (tem_estados) {
        for (int k = ini_valor[CH_ESTADOS] + 1; k < fim_valor[CH_ESTADOS]; k++) {
            if (l->v[k].tipo == TK_TEXTO) adicionar_estado(af, l->v[k].texto);
        }
    } else {
        aviso("%s: chave \"estados\" nao encontrada; os estados serao os das transicoes.", nome_af);
    }

    /* 4) Iniciais e finais */
    if (ini_valor[CH_INICIAIS] != -1) {
        marcar_estados(l, ini_valor[CH_INICIAIS], fim_valor[CH_INICIAIS], af, af->eh_inicial,
                       NOME_CHAVE[CH_INICIAIS], tem_estados, nome_af);
    }
    if (ini_valor[CH_FINAIS] != -1) {
        marcar_estados(l, ini_valor[CH_FINAIS], fim_valor[CH_FINAIS], af, af->eh_final,
                       NOME_CHAVE[CH_FINAIS], tem_estados, nome_af);
    } else {
        aviso("%s: chave \"estados-finais\" nao encontrada; o automato fica sem estados finais.", nome_af);
    }

    /* 5) Transicoes */
    if (ini_valor[CH_TRANSICOES] != -1) {
        ler_transicoes(l, ini_valor[CH_TRANSICOES], fim_valor[CH_TRANSICOES], af,
                       tem_estados, tem_alfabeto, nome_af);
    } else {
        aviso("%s: chave \"transicoes\" nao encontrada; o automato fica sem transicoes.", nome_af);
    }

    if (contar_estados_iniciais(af) == 0) {
        aviso("%s: nenhum estado inicial definido (chave \"estados-iniciais\").", nome_af);
    }
}

/* Le o arquivo inteiro para um buffer terminado em '\0'. Retorna NULL se falhar. */
static char *ler_arquivo_inteiro(const char *caminho, long *tamanho) {
    FILE *arq = fopen(caminho, "rb");
    if (arq == NULL) {
        printf("[ERRO] Nao foi possivel abrir o arquivo \"%s\".\n", caminho);
        return NULL;
    }
    char *buf = NULL;
    long tam = -1;
    if (fseek(arq, 0, SEEK_END) == 0) tam = ftell(arq);
    if (tam >= 0 && fseek(arq, 0, SEEK_SET) == 0) {
        buf = malloc((size_t)tam + 1);
        if (buf != NULL) {
            size_t lidos = fread(buf, 1, (size_t)tam, arq);
            buf[lidos] = '\0';
            *tamanho = (long)lidos;
        }
    }
    fclose(arq);
    if (buf == NULL) {
        printf("[ERRO] Falha ao ler o arquivo \"%s\".\n", caminho);
    }
    return buf;
}

int carregar_automatos_arquivo(const char *caminho, ArquivoAutomatos *dados) {
    long tamanho = 0;
    char *buf = ler_arquivo_inteiro(caminho, &tamanho);
    if (buf == NULL) return 0;

    char *textos = malloc((size_t)tamanho * 2 + 2);
    ListaTokens tokens = { NULL, 0, 0 };
    int ok = 0;

    if (textos == NULL) {
        printf("[ERRO] Memoria insuficiente para ler o arquivo.\n");
    } else if (tokenizar(buf, textos, &tokens)) {
        /* Localiza "automato 1" e "automato 2" (o '{' e o '}' do corpo de cada um) */
        int abre[3] = { -1, -1, -1 };
        int fecha[3] = { -1, -1, -1 };
        for (int i = 0; i < tokens.qtd; i++) {
            if (tokens.v[i].tipo != TK_TEXTO) continue;
            int num = numero_do_automato(tokens.v[i].texto);
            if (num == 0) continue;

            int j = i + 1;
            if (j < tokens.qtd && tokens.v[j].tipo == TK_DOIS_PONTOS) j++;
            if (j >= tokens.qtd || tokens.v[j].tipo != TK_ABRE) continue; /* nao e uma chave */

            int f = fim_do_grupo(&tokens, j);
            if (abre[num] != -1) {
                aviso("\"%s\" aparece mais de uma vez (linha %d); vale o primeiro.",
                      tokens.v[i].texto, tokens.v[i].linha);
            } else {
                abre[num] = j;
                fecha[num] = f;
            }
            i = f;
        }

        /* Le num temporario: se der erro, `dados` continua como estava */
        static ArquivoAutomatos temp;
        inicializar_automato(&temp.automato1);
        inicializar_automato(&temp.automato2);
        temp.tem_automato2 = (abre[2] != -1);

        if (abre[1] == -1) {
            printf("[ERRO] O arquivo \"%s\" nao tem a chave \"automato 1\".\n", caminho);
        } else {
            ler_automato(&tokens, abre[1], fecha[1], &temp.automato1, "automato 1");
            if (temp.tem_automato2) {
                ler_automato(&tokens, abre[2], fecha[2], &temp.automato2, "automato 2");
            }
        }

        if (abre[1] == -1) {
            /* erro ja informado acima */
        } else if (temp.automato1.qtd_estados == 0) {
            printf("[ERRO] O \"automato 1\" do arquivo \"%s\" nao tem nenhum estado.\n", caminho);
        } else if (temp.tem_automato2 && temp.automato2.qtd_estados == 0) {
            printf("[ERRO] O \"automato 2\" do arquivo \"%s\" nao tem nenhum estado.\n", caminho);
        } else {
            *dados = temp;
            ok = 1;
        }
    }

    free(tokens.v);
    free(textos);
    free(buf);
    return ok;
}

/* ============================================================================
 * [FUNCIONALIDADE 10] EXPORTACAO
 * ============================================================================ */

static void escrever_texto(FILE *arq, const char *s) {
    fputc('"', arq);
    for (; *s; s++) {
        if (*s == '"' || *s == '\\') fputc('\\', arq);
        fputc(*s, arq);
    }
    fputc('"', arq);
}

/* Escreve ["Q0", "Q1"] com os estados marcados em `filtro` (NULL = todos) */
static void escrever_estados(FILE *arq, const Automato *af, const unsigned char *filtro) {
    int primeiro = 1;
    fputc('[', arq);
    for (int i = 0; i < af->qtd_estados; i++) {
        if (filtro != NULL && !filtro[i]) continue;
        if (!primeiro) fputs(", ", arq);
        escrever_texto(arq, af->estados[i]);
        primeiro = 0;
    }
    fputc(']', arq);
}

static void escrever_transicao(FILE *arq, int *primeira, const char *origem,
                               const char *destino, const char *simbolo) {
    fputs(*primeira ? "\n      [" : ",\n      [", arq);
    escrever_texto(arq, origem);
    fputs(", ", arq);
    escrever_texto(arq, destino);
    fputs(", ", arq);
    escrever_texto(arq, simbolo);
    fputc(']', arq);
    *primeira = 0;
}

/* Escreve o bloco  "nome": { ... }  de um automato (sem quebra de linha no fim) */
static void escrever_automato(FILE *arq, const Automato *af, const char *nome_automato) {
    fputs("  ", arq);
    escrever_texto(arq, nome_automato);
    fputs(": {\n", arq);

    fputs("    \"alfabeto\": [", arq);
    for (int s = 0; s < af->qtd_simbolos; s++) {
        if (s > 0) fputs(", ", arq);
        escrever_texto(arq, af->alfabeto[s]);
    }
    fputs("],\n", arq);

    fputs("    \"estados\": ", arq);
    escrever_estados(arq, af, NULL);
    fputs(",\n    \"estados-finais\": ", arq);
    escrever_estados(arq, af, af->eh_final);
    fputs(",\n    \"estados-iniciais\": ", arq);
    escrever_estados(arq, af, af->eh_inicial);

    /* Transicoes agrupadas por origem e destino; as lambda saem como "&" */
    fputs(",\n    \"transicoes\": [", arq);
    int primeira = 1;
    for (int u = 0; u < af->qtd_estados; u++) {
        for (int v = 0; v < af->qtd_estados; v++) {
            for (int s = 0; s < af->qtd_simbolos; s++) {
                if (af->transicoes[u][s][v]) {
                    escrever_transicao(arq, &primeira, af->estados[u], af->estados[v], af->alfabeto[s]);
                }
            }
            if (af->transicoes_lambda[u][v]) {
                escrever_transicao(arq, &primeira, af->estados[u], af->estados[v], SIMBOLO_LAMBDA);
            }
        }
    }
    fputs(primeira ? "]\n" : "\n    ]\n", arq);
    fputs("  }", arq);
}

/* Fecha o arquivo e confere se tudo foi gravado. Retorna 1 se deu certo. */
static int fechar_arquivo_exportado(FILE *arq, const char *caminho) {
    int erro = ferror(arq);
    if (fclose(arq) != 0 || erro) {
        printf("[ERRO] Falha ao gravar o arquivo \"%s\".\n", caminho);
        return 0;
    }
    return 1;
}

int exportar_automato_arquivo(const char *caminho, const Automato *af, const char *nome_automato) {
    FILE *arq = fopen(caminho, "w");
    if (arq == NULL) {
        printf("[ERRO] Nao foi possivel criar o arquivo \"%s\".\n", caminho);
        return 0;
    }
    fputs("{\n", arq);
    escrever_automato(arq, af, nome_automato);
    fputs("\n}\n", arq);

    if (!fechar_arquivo_exportado(arq, caminho)) return 0;
    printf("Automato exportado com sucesso para \"%s\".\n", caminho);
    return 1;
}

int exportar_dois_automatos_arquivo(const char *caminho, const Automato *af1, const Automato *af2) {
    FILE *arq = fopen(caminho, "w");
    if (arq == NULL) {
        printf("[ERRO] Nao foi possivel criar o arquivo \"%s\".\n", caminho);
        return 0;
    }
    fputs("{\n", arq);
    escrever_automato(arq, af1, "automato 1");
    fputs(",\n", arq);
    escrever_automato(arq, af2, "automato 2");
    fputs("\n}\n", arq);

    if (!fechar_arquivo_exportado(arq, caminho)) return 0;
    printf("Automatos 1 e 2 exportados com sucesso para \"%s\".\n", caminho);
    return 1;
}
