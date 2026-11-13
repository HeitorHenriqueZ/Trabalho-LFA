/* ============================================================================
 * PROGRAMA PRINCIPAL - TRABALHO DE LFA (EM C PURO)
 * ============================================================================
 * Menu interativo integrando as 10 funcionalidades do quadro.
 * ============================================================================ */

#include "automato.h"
#include <ctype.h>
#include <dirent.h>

/* ============================================================================
 * ESCOLHA DE ARQUIVOS PELA LISTA (opcoes 11 e 5)
 * ============================================================================
 * Em vez de digitar o caminho, o usuario escolhe o arquivo pelo numero:
 *   - opcao 11 (automatos): exemplos/, docs/ e a pasta atual (onde ficam os
 *     arquivos exportados pela opcao 10);
 *   - opcao 5 (palavras):   exemplos/palavras/ e a pasta atual.
 * Um arquivo e de automato se tiver um "automato 1"; os demais .txt sao
 * considerados arquivos de palavras. */

#define MAX_ARQUIVOS_LISTA 64
#define TAM_CAMINHO_LISTA  300

typedef enum { ARQ_AUTOMATO, ARQ_PALAVRAS } TipoArquivo;

/* Compara a extensao do arquivo sem diferenciar maiusculas ("txt", "json") */
static int tem_extensao(const char *nome, const char *extensao) {
    const char *ponto = strrchr(nome, '.');
    if (ponto == NULL) return 0;
    const char *p = ponto + 1;
    for (; *p && *extensao; p++, extensao++) {
        if (tolower((unsigned char)*p) != *extensao) return 0;
    }
    return *p == '\0' && *extensao == '\0';
}

/* Olha o comeco do arquivo para saber se ele tem um "automato 1" */
static int parece_arquivo_de_automato(const char *caminho) {
    FILE *arq = fopen(caminho, "rb");
    if (arq == NULL) return 0;
    char buf[4096];
    size_t lidos = fread(buf, 1, sizeof(buf) - 1, arq);
    fclose(arq);
    buf[lidos] = '\0';
    return strstr(buf, "mato 1") != NULL || strstr(buf, "mato1") != NULL ||
           strstr(buf, "mato\"") != NULL;
}

static int arquivo_e_do_tipo(const char *caminho, const char *nome, TipoArquivo tipo) {
    if (tipo == ARQ_AUTOMATO) {
        return (tem_extensao(nome, "txt") || tem_extensao(nome, "json")) &&
               parece_arquivo_de_automato(caminho);
    }
    return tem_extensao(nome, "txt") && !parece_arquivo_de_automato(caminho);
}

static int comparar_caminhos(const void *a, const void *b) {
    return strcmp((const char *)a, (const char *)b);
}

static int listar_arquivos(char lista[][TAM_CAMINHO_LISTA], int max, TipoArquivo tipo) {
    static const char *pastas_automato[] = { "exemplos", "docs", ".", NULL };
    static const char *pastas_palavras[] = { "exemplos/palavras", ".", NULL };
    const char **pastas = (tipo == ARQ_AUTOMATO) ? pastas_automato : pastas_palavras;
    int total = 0;

    for (int p = 0; pastas[p] != NULL; p++) {
        DIR *dir = opendir(pastas[p]);
        if (dir == NULL) continue;

        int inicio = total;
        struct dirent *item;
        while ((item = readdir(dir)) != NULL && total < max) {
            char caminho[TAM_CAMINHO_LISTA];
            if (strcmp(pastas[p], ".") == 0) {
                snprintf(caminho, sizeof(caminho), "%s", item->d_name);
            } else {
                snprintf(caminho, sizeof(caminho), "%s/%s", pastas[p], item->d_name);
            }
            if (strlen(caminho) >= 256) continue; /* nao caberia no `caminho` do main */
            if (!arquivo_e_do_tipo(caminho, item->d_name, tipo)) continue;
            strcpy(lista[total++], caminho);
        }
        closedir(dir);

        /* Ordem alfabetica dentro de cada pasta (a numeracao fica sempre igual) */
        qsort(lista + inicio, (size_t)(total - inicio), sizeof(lista[0]), comparar_caminhos);
    }
    return total;
}

/* Descarta o resto da linha digitada. Retorna 0 se a entrada acabou (EOF). */
static int descartar_linha(void) {
    int c;
    while ((c = getchar()) != '\n') {
        if (c == EOF) return 0;
    }
    return 1;
}

/* Le um numero entre `min` e `max`, perguntando de novo se a resposta for
 * invalida (letra ou numero fora do intervalo). Retorna -1 se a entrada acabar. */
static int ler_opcao(const char *pergunta, int min, int max) {
    while (1) {
        int valor;
        printf("%s", pergunta);
        if (scanf("%d", &valor) == 1 && valor >= min && valor <= max) {
            return valor;
        }
        if (!descartar_linha()) return -1;
        printf("Opcao invalida! Digite um numero de %d a %d.\n", min, max);
    }
}

/* Mostra a lista e grava em `caminho` (256 bytes) o arquivo escolhido.
 * O usuario digita o numero do arquivo ou o caminho de outro arquivo; se a
 * resposta for invalida, pergunta de novo. Retorna 1 se escolheu um arquivo,
 * 0 se escolheu voltar ([0]) ou se a entrada acabou. */
static int escolher_arquivo(char caminho[256], TipoArquivo tipo) {
    static char lista[MAX_ARQUIVOS_LISTA][TAM_CAMINHO_LISTA];
    int qtd = listar_arquivos(lista, MAX_ARQUIVOS_LISTA, tipo);

    if (tipo == ARQ_AUTOMATO) {
        printf("\n--- ARQUIVOS DE AUTOMATO DISPONIVEIS ---\n");
        if (qtd == 0) printf(" (nenhum encontrado em exemplos/, docs/ ou na pasta atual)\n");
    } else {
        printf("\n--- ARQUIVOS DE PALAVRAS DISPONIVEIS ---\n");
        if (qtd == 0) printf(" (nenhum encontrado em exemplos/palavras/ ou na pasta atual)\n");
    }
    for (int i = 0; i < qtd; i++) {
        printf(" [%d] %s\n", i + 1, lista[i]);
    }
    printf(" [0] Voltar ao menu\n");

    while (1) {
        char entrada[256];
        printf("Digite o numero do arquivo (ou o caminho de outro arquivo): ");
        if (scanf("%255s", entrada) != 1) return 0; /* a entrada acabou */
        descartar_linha();

        /* Resposta numerica: escolhe da lista */
        char *fim_numero;
        long numero = strtol(entrada, &fim_numero, 10);
        if (fim_numero != entrada && *fim_numero == '\0') {
            if (numero == 0) return 0;
            if (numero >= 1 && numero <= qtd) {
                strcpy(caminho, lista[numero - 1]);
                printf("Arquivo escolhido: \"%s\"\n", caminho);
                return 1;
            }
            printf("Opcao invalida! Digite um numero de 0 a %d.\n", qtd);
            continue;
        }

        /* Qualquer outra coisa: e o caminho de um arquivo */
        FILE *teste = fopen(entrada, "r");
        if (teste == NULL) {
            printf("[ERRO] Arquivo \"%s\" nao encontrado. Tente de novo.\n", entrada);
            continue;
        }
        fclose(teste);
        strcpy(caminho, entrada);
        return 1;
    }
}

static void limpar_tela(void) {
    fflush(stdout);
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* ============================================================================
 * HISTORICO DO AUTOMATO ATUAL
 * ============================================================================
 * Guarda de onde o automato veio (arquivo ou exemplo pronto) e quais operacoes
 * ja foram aplicadas, para mostrar no titulo da opcao 5. Ex:
 *   "exemplos/exemplo_quadro.json > [2] AFN-Lambda p/ AFN > [3] AFN p/ AFD" */

#define TAM_HISTORICO 512
static char historico_automato1[TAM_HISTORICO]; /* descreve dados.automato1 */
static char historico_resultado[TAM_HISTORICO]; /* descreve ultimo_resultado */
static char origem_dados[TAM_HISTORICO];        /* de onde vieram os automatos 1 e 2 */

/* Novo automato carregado (arquivo ou exemplo): o historico recomeca */
static void definir_origem(const char *origem) {
    snprintf(origem_dados, sizeof(origem_dados), "%s", origem);
    snprintf(historico_automato1, sizeof(historico_automato1), "%s", origem);
    strcpy(historico_resultado, historico_automato1);
}

/* Opcoes 1 a 4: o resultado substitui o automato 1 */
static void registrar_operacao_no_automato1(const char *operacao) {
    size_t tam = strlen(historico_automato1);
    snprintf(historico_automato1 + tam, sizeof(historico_automato1) - tam, " > %s", operacao);
    strcpy(historico_resultado, historico_automato1);
}

/* Opcoes 6 a 9: o resultado nao substitui o automato 1 */
static void registrar_operacao_no_resultado(const char *operacao) {
    strcpy(historico_resultado, historico_automato1);
    size_t tam = strlen(historico_resultado);
    snprintf(historico_resultado + tam, sizeof(historico_resultado) - tam, " > %s", operacao);
}

/* Garante que o automato passado para as opcoes 4, 6, 7, 8 e 9 seja um AFD,
 * aplicando o pipeline (1 -> 2 -> 3) quando necessario.
 * O resultado e escrito em `saida` (em vez de retornado por valor) para nao
 * criar copias extras de ~138 KB na pilha. */
static void garantir_afd(const Automato *af, Automato *saida) {
    *saida = *af;
    if (contar_estados_iniciais(saida) > 1) {
        *saida = converter_multiplos_iniciais_para_lambda(saida);
    }
    if (saida->possui_lambda) {
        *saida = converter_afn_lambda_para_afn(saida);
    }
    if (!eh_afd(saida)) {
        *saida = converter_afn_para_afd(saida);
    }
}

/* ============================================================================
 * OPCAO 10: EXPORTAR
 * ============================================================================
 * Pergunta o que exportar (ultimo resultado, automato 1, automato 2 ou os
 * dois no mesmo arquivo) e o nome do arquivo. Se o arquivo ja existir, pede
 * confirmacao antes de sobrescrever. O arquivo pode ser lido de volta pela
 * opcao 11 (ele aparece na lista se ficar na pasta do projeto). */
static void opcao_exportar(const ArquivoAutomatos *dados, const Automato *ultimo_resultado) {
    printf("\n--- EXPORTAR AUTOMATO ---\n");
    printf(" [1] Ultimo resultado - %s\n", historico_resultado);
    printf(" [2] Automato 1       - %s\n", historico_automato1);
    int max = 2;
    if (dados->tem_automato2) {
        printf(" [3] Automato 2       - %s\n", origem_dados);
        printf(" [4] Automato 1 e automato 2 no mesmo arquivo\n");
        max = 4;
    }
    printf(" [0] Voltar ao menu\n");

    int escolha = ler_opcao("O que deseja exportar? ", 0, max);
    if (escolha <= 0) return;

    char caminho[256];
    printf("Nome do arquivo (ex: resultado.json): ");
    if (scanf("%255s", caminho) != 1) return;
    descartar_linha();

    FILE *existente = fopen(caminho, "r");
    if (existente != NULL) {
        fclose(existente);
        printf("O arquivo \"%s\" ja existe.\n", caminho);
        if (ler_opcao("Sobrescrever? [1] Sim  [0] Nao: ", 0, 1) != 1) {
            printf("Exportacao cancelada.\n");
            return;
        }
    }

    switch (escolha) {
        case 1: exportar_automato_arquivo(caminho, ultimo_resultado, "automato 1"); break;
        case 2: exportar_automato_arquivo(caminho, &dados->automato1, "automato 1"); break;
        /* Sozinho, o automato 2 e salvo como "automato 1" para poder ser carregado */
        case 3: exportar_automato_arquivo(caminho, &dados->automato2, "automato 1"); break;
        default: exportar_dois_automatos_arquivo(caminho, &dados->automato1, &dados->automato2); break;
    }
}

static void exibir_menu(void) {
    printf("\n==================== MENU - TRABALHO LFA ====================\n");
    printf(" [1]  Converter AFN (multiplos iniciais) p/ AFN-Lambda\n");
    printf(" [2]  Converter AFN-Lambda p/ AFN\n");
    printf(" [3]  Converter AFN p/ AFD\n");
    printf(" [4]  Minimizar AFD\n");
    printf(" [5]  Testar palavras (Terminal ou Arquivo .txt)\n");
    printf(" [6]  Realizar Uniao de automatos (AFD - 2)\n");
    printf(" [7]  Realizar Interseccao de AF (AFD - 2)\n");
    printf(" [8]  Realizar Subtracao de AF (AFD - 2)\n");
    printf(" [9]  Realizar Complemento de AF (AFD - 1)\n");
    printf(" [10] Exportar AF para arquivo\n");
    printf("-------------------------------------------------------------\n");
    printf(" [11] Carregar arquivo de entrada (.json / .txt)\n");
    printf("------------- EXEMPLOS PRONTOS (teste independente) ---------\n");
    printf(" [12] 2 AFDs prontos                  (Parte 4: itens 6 a 9)\n");
    printf(" [13] AFN-Lambda do quadro            (Parte 2: itens 2 e 5)\n");
    printf(" [14] AFN com 2 estados iniciais      (Parte 2: item 1)\n");
    printf(" [15] AFN sem lambda                  (Parte 3: item 3)\n");
    printf(" [16] AFD nao minimo                  (Parte 3: item 4)\n");
    printf("-------------------------------------------------------------\n");
    printf(" [17] Visualizar automatos atuais no terminal\n");
    printf(" [0]  Sair\n");
    printf("=============================================================\n");
    printf("Escolha uma opcao: ");
}

int main(int argc, char *argv[]) {
    /* Variaveis estaticas para nao ocupar a pilha (stack) de 1 MB do Windows.
     * `afd1` e `afd2` sao buffers reaproveitados pelas opcoes 4, 6, 7, 8 e 9
     * (NAO declare `Automato` local dentro dos cases, cada um tem ~138 KB!). */
    static ArquivoAutomatos dados;
    static Automato ultimo_resultado;
    static Automato afd1, afd2;

    carregar_exemplo_padrao(&dados);
    ultimo_resultado = dados.automato1;
    definir_origem("exemplo pronto [13]");

    if (argc > 1) {
        printf("Tentando carregar arquivo passado por argumento: %s\n", argv[1]);
        if (carregar_automatos_arquivo(argv[1], &dados)) {
            ultimo_resultado = dados.automato1;
            definir_origem(argv[1]);
        }
    }

    int opcao = -1;
    char caminho[256];

    while (1) {
        exibir_menu();
        if (scanf("%d", &opcao) != 1) {
            if (!descartar_linha()) {
                printf("\nEncerrando programa...\n"); /* a entrada acabou */
                break;
            }
            limpar_tela();
            printf("Opcao invalida! Digite o numero de uma opcao do menu.\n");
            continue;
        }
        if (opcao == 0) {
            printf("Encerrando programa...\n");
            break;
        }

        limpar_tela();

        switch (opcao) {
            case 1:
                ultimo_resultado = converter_multiplos_iniciais_para_lambda(&dados.automato1);
                dados.automato1 = ultimo_resultado;
                registrar_operacao_no_automato1("[1] AFN p/ AFN-Lambda");
                imprimir_automato_terminal(&ultimo_resultado, "RESULTADO (1): AFN-LAMBDA");
                break;

            case 2:
                if (contar_estados_iniciais(&dados.automato1) > 1) {
                    dados.automato1 = converter_multiplos_iniciais_para_lambda(&dados.automato1);
                }
                ultimo_resultado = converter_afn_lambda_para_afn(&dados.automato1);
                dados.automato1 = ultimo_resultado;
                registrar_operacao_no_automato1("[2] AFN-Lambda p/ AFN");
                imprimir_automato_terminal(&ultimo_resultado, "RESULTADO (2): AFN (SEM LAMBDA)");
                break;

            case 3:
                if (contar_estados_iniciais(&dados.automato1) > 1) {
                    dados.automato1 = converter_multiplos_iniciais_para_lambda(&dados.automato1);
                }
                if (dados.automato1.possui_lambda) {
                    dados.automato1 = converter_afn_lambda_para_afn(&dados.automato1);
                }
                ultimo_resultado = converter_afn_para_afd(&dados.automato1);
                dados.automato1 = ultimo_resultado;
                registrar_operacao_no_automato1("[3] AFN p/ AFD");
                imprimir_automato_terminal(&ultimo_resultado, "RESULTADO (3): AFD");
                break;

            case 4:
                garantir_afd(&dados.automato1, &afd1);
                ultimo_resultado = minimizar_afd(&afd1);
                dados.automato1 = ultimo_resultado;
                registrar_operacao_no_automato1("[4] AFD minimo");
                imprimir_automato_terminal(&ultimo_resultado, "RESULTADO (4): AFD MINIMO");
                break;

            case 5: {
                int modo = 1;
                /* Mostra antes em qual automato as palavras serao testadas */
                char titulo[TAM_HISTORICO + 32];
                snprintf(titulo, sizeof(titulo), "AUTOMATO ATUAL - %s", historico_resultado);
                imprimir_automato_terminal(&ultimo_resultado, titulo);
                /* Pergunta de novo ate o usuario digitar 1, 2 ou 0 */
                modo = ler_opcao("Testar palavras por: [1] Terminal  [2] Arquivo .txt  [0] Voltar: ", 0, 2);
                if (modo == 1) {
                    testar_palavras_terminal(&ultimo_resultado);
                } else if (modo == 2) {
                    if (escolher_arquivo(caminho, ARQ_PALAVRAS)) {
                        testar_palavras_arquivo(&ultimo_resultado, caminho);
                    }
                }
                break;
            }

            case 6:
                if (!dados.tem_automato2) {
                    printf("[AVISO] O arquivo atual nao possui 'automato 2'!\n");
                } else {
                    garantir_afd(&dados.automato1, &afd1);
                    garantir_afd(&dados.automato2, &afd2);
                    ultimo_resultado = uniao_afd(&afd1, &afd2);
                    registrar_operacao_no_resultado("[6] uniao com automato 2");
                    imprimir_automato_terminal(&ultimo_resultado, "RESULTADO (6): UNIAO DE AFDs");
                }
                break;

            case 7:
                if (!dados.tem_automato2) {
                    printf("[AVISO] O arquivo atual nao possui 'automato 2'!\n");
                } else {
                    garantir_afd(&dados.automato1, &afd1);
                    garantir_afd(&dados.automato2, &afd2);
                    ultimo_resultado = interseccao_afd(&afd1, &afd2);
                    registrar_operacao_no_resultado("[7] interseccao com automato 2");
                    imprimir_automato_terminal(&ultimo_resultado, "RESULTADO (7): INTERSECCAO DE AFDs");
                }
                break;

            case 8:
                if (!dados.tem_automato2) {
                    printf("[AVISO] O arquivo atual nao possui 'automato 2'!\n");
                } else {
                    garantir_afd(&dados.automato1, &afd1);
                    garantir_afd(&dados.automato2, &afd2);
                    ultimo_resultado = subtracao_afd(&afd1, &afd2);
                    registrar_operacao_no_resultado("[8] subtracao do automato 2");
                    imprimir_automato_terminal(&ultimo_resultado, "RESULTADO (8): SUBTRACAO DE AFDs");
                }
                break;

            case 9:
                garantir_afd(&dados.automato1, &afd1);
                ultimo_resultado = complemento_afd(&afd1);
                registrar_operacao_no_resultado("[9] complemento");
                imprimir_automato_terminal(&ultimo_resultado, "RESULTADO (9): COMPLEMENTO DO AFD");
                break;

            case 10:
                opcao_exportar(&dados, &ultimo_resultado);
                break;

            case 11:
                if (escolher_arquivo(caminho, ARQ_AUTOMATO) &&
                    carregar_automatos_arquivo(caminho, &dados)) {
                    ultimo_resultado = dados.automato1;
                    definir_origem(caminho);
                    printf("Arquivo carregado com sucesso!\n");
                }
                break;

            case 12:
                carregar_exemplo_2_afds(&dados);
                ultimo_resultado = dados.automato1;
                definir_origem("exemplo pronto [12]");
                printf("Exemplo com 2 AFDs prontos carregado na memoria!\n");
                imprimir_automato_terminal(&dados.automato1, "AUTOMATO 1 (AFD)");
                imprimir_automato_terminal(&dados.automato2, "AUTOMATO 2 (AFD)");
                break;

            case 13:
                carregar_exemplo_padrao(&dados);
                ultimo_resultado = dados.automato1;
                definir_origem("exemplo pronto [13]");
                printf("Exemplo AFN-Lambda do quadro carregado na memoria!\n");
                imprimir_automato_terminal(&dados.automato1, "AUTOMATO 1 (AFN-LAMBDA DO QUADRO)");
                break;

            case 14:
                carregar_exemplo_multiplos_iniciais(&dados);
                ultimo_resultado = dados.automato1;
                definir_origem("exemplo pronto [14]");
                printf("Exemplo AFN com 2 estados iniciais carregado na memoria!\n");
                imprimir_automato_terminal(&dados.automato1, "AUTOMATO 1 (AFN COM 2 INICIAIS)");
                break;

            case 15:
                carregar_exemplo_afn_sem_lambda(&dados);
                ultimo_resultado = dados.automato1;
                definir_origem("exemplo pronto [15]");
                printf("Exemplo AFN sem lambda carregado na memoria!\n");
                imprimir_automato_terminal(&dados.automato1, "AUTOMATO 1 (AFN SEM LAMBDA)");
                break;

            case 16:
                carregar_exemplo_afd_nao_minimo(&dados);
                ultimo_resultado = dados.automato1;
                definir_origem("exemplo pronto [16]");
                printf("Exemplo AFD nao minimo carregado na memoria!\n");
                imprimir_automato_terminal(&dados.automato1, "AUTOMATO 1 (AFD NAO MINIMO)");
                break;

            case 17:
                imprimir_automato_terminal(&dados.automato1, "AUTOMATO 1 (ATUAL)");
                if (dados.tem_automato2) {
                    imprimir_automato_terminal(&dados.automato2, "AUTOMATO 2 (ATUAL)");
                }
                break;

            default:
                printf("Opcao invalida!\n");
                break;
        }
    }

    return 0;
}
