/* ============================================================================
 * PROGRAMA PRINCIPAL - TRABALHO DE LFA (EM C PURO)
 * ============================================================================
 * Menu interativo integrando as 10 funcionalidades do quadro.
 * ============================================================================ */

#include "automato.h"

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
    printf(" [10] Exportar AF resultante para arquivo\n");
    printf("-------------------------------------------------------------\n");
    printf(" [11] Carregar arquivo de entrada (.txt / .json)\n");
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

    if (argc > 1) {
        printf("Tentando carregar arquivo passado por argumento: %s\n", argv[1]);
        if (carregar_automatos_arquivo(argv[1], &dados)) {
            ultimo_resultado = dados.automato1;
        }
    }

    int opcao = -1;
    char caminho[256];

    while (1) {
        exibir_menu();
        if (scanf("%d", &opcao) != 1) {
            break;
        }
        if (opcao == 0) {
            printf("Encerrando programa...\n");
            break;
        }

        switch (opcao) {
            case 1:
                ultimo_resultado = converter_multiplos_iniciais_para_lambda(&dados.automato1);
                dados.automato1 = ultimo_resultado;
                imprimir_automato_terminal(&ultimo_resultado, "RESULTADO (1): AFN-LAMBDA");
                break;

            case 2:
                if (contar_estados_iniciais(&dados.automato1) > 1) {
                    dados.automato1 = converter_multiplos_iniciais_para_lambda(&dados.automato1);
                }
                ultimo_resultado = converter_afn_lambda_para_afn(&dados.automato1);
                dados.automato1 = ultimo_resultado;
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
                imprimir_automato_terminal(&ultimo_resultado, "RESULTADO (3): AFD");
                break;

            case 4:
                garantir_afd(&dados.automato1, &afd1);
                ultimo_resultado = minimizar_afd(&afd1);
                dados.automato1 = ultimo_resultado;
                imprimir_automato_terminal(&ultimo_resultado, "RESULTADO (4): AFD MINIMO");
                break;

            case 5: {
                int modo = 1;
                printf("Testar palavras por: [1] Terminal  [2] Arquivo .txt: ");
                if (scanf("%d", &modo) == 1 && modo == 2) {
                    printf("Digite o caminho do arquivo .txt de palavras (ex: exemplos/palavras_teste.txt): ");
                    scanf("%255s", caminho);
                    testar_palavras_arquivo(&ultimo_resultado, caminho);
                } else {
                    testar_palavras_terminal(&ultimo_resultado);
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
                    imprimir_automato_terminal(&ultimo_resultado, "RESULTADO (8): SUBTRACAO DE AFDs");
                }
                break;

            case 9:
                garantir_afd(&dados.automato1, &afd1);
                ultimo_resultado = complemento_afd(&afd1);
                imprimir_automato_terminal(&ultimo_resultado, "RESULTADO (9): COMPLEMENTO DO AFD");
                break;

            case 10:
                printf("Digite o caminho para exportar (ex: saida_automato.txt): ");
                scanf("%255s", caminho);
                exportar_automato_arquivo(caminho, &ultimo_resultado, "automato 1");
                break;

            case 11:
                printf("Digite o caminho do arquivo de entrada (ex: exemplos/exemplo_quadro.txt): ");
                scanf("%255s", caminho);
                if (carregar_automatos_arquivo(caminho, &dados)) {
                    ultimo_resultado = dados.automato1;
                    printf("Arquivo carregado com sucesso!\n");
                }
                break;

            case 12:
                carregar_exemplo_2_afds(&dados);
                ultimo_resultado = dados.automato1;
                printf("Exemplo com 2 AFDs prontos carregado na memoria!\n");
                imprimir_automato_terminal(&dados.automato1, "AUTOMATO 1 (AFD)");
                imprimir_automato_terminal(&dados.automato2, "AUTOMATO 2 (AFD)");
                break;

            case 13:
                carregar_exemplo_padrao(&dados);
                ultimo_resultado = dados.automato1;
                printf("Exemplo AFN-Lambda do quadro carregado na memoria!\n");
                imprimir_automato_terminal(&dados.automato1, "AUTOMATO 1 (AFN-LAMBDA DO QUADRO)");
                break;

            case 14:
                carregar_exemplo_multiplos_iniciais(&dados);
                ultimo_resultado = dados.automato1;
                printf("Exemplo AFN com 2 estados iniciais carregado na memoria!\n");
                imprimir_automato_terminal(&dados.automato1, "AUTOMATO 1 (AFN COM 2 INICIAIS)");
                break;

            case 15:
                carregar_exemplo_afn_sem_lambda(&dados);
                ultimo_resultado = dados.automato1;
                printf("Exemplo AFN sem lambda carregado na memoria!\n");
                imprimir_automato_terminal(&dados.automato1, "AUTOMATO 1 (AFN SEM LAMBDA)");
                break;

            case 16:
                carregar_exemplo_afd_nao_minimo(&dados);
                ultimo_resultado = dados.automato1;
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
