/* ============================================================================
 * PARTE 1: PARSER DO ARQUIVO DE ENTRADA E EXPORTACAO DE AUTOMATOS (10)
 * ============================================================================
 * Arquivo exclusivo do Integrante 1.
 *
 * Responsabilidades:
 *   - Ler o arquivo de entrada no formato do quadro ("automato 1" e "automato 2")
 *   - [Funcionalidade 10] Exportar um Automato no formato do quadro
 * ============================================================================ */

#include "automato.h"

int carregar_automatos_arquivo(const char *caminho, ArquivoAutomatos *dados) {
    /* TODO (Parte 1): Implementar a leitura do arquivo no formato do quadro:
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
     *   "automato 2": { ... } // opcional
     * }
     *
     * Esse e o formato EXATO do quadro (foto em docs/formato_entrada_quadro.jpeg,
     * transcrita em docs/formato_entrada_quadro.txt): um unico objeto `{ }` com
     * "automato 1" e, opcionalmente, "automato 2"; conjuntos entre `{ }`;
     * transicoes como lista `[ ]` de triplas ["origem", "destino", "simbolo"];
     * lambda escrito como "&".
     *
     * DICAS IMPORTANTES PARA O PARSER:
     *   1. Nao dependa da ordem das chaves ("alfabeto", "estados", etc.).
     *   2. O arquivo do professor pode vir com pequenas variacoes do quadro. Compare
     *      as chaves IGNORANDO espaco, hifen, underline e maiusculas, assim todas
     *      estas formas sao aceitas:
     *      - "automato 1" / "automato1" / "Automato 1"
     *      - "estados-finais" / "estados finais" / "estados_finais"
     *      - "estados-iniciais" / "estados iniciais" / "estados_iniciais"
     *   3. Aceite listas delimitadas tanto por `{ ... }` quanto por `[ ... ]`,
     *      inclusive na lista de transicoes.
     *   3b. Seja tolerante com: `:` faltando depois da chave (no quadro, "transicoes"
     *      esta sem `:`), virgula sobrando antes de `]`/`}`, e "automato 2" escrito
     *      como um segundo objeto separado (`{ "automato 1": {...} }, { "automato 2": {...} }`).
     *      O arquivo `exemplos/exemplo_variacoes_formato.txt` junta essas variacoes.
     *   4. Use as funcoes prontas de `automato_utils.c`:
     *      - inicializar_automato(&dados->automato1);
     *      - adicionar_simbolo(&dados->automato1, "a");
     *      - int idx = adicionar_estado(&dados->automato1, "Q0");
     *      - dados->automato1.eh_inicial[idx] = 1;
     *      - dados->automato1.eh_final[idx] = 1;
     *      - adicionar_transicao(&dados->automato1, "Q0", "Q1", "a");
     *        (`adicionar_transicao` ja reconhece "&" como lambda sozinha!)
     *   5. OBRIGATORIO: chamar `inicializar_automato` nos DOIS automatos antes de ler e
     *      definir `dados->tem_automato2 = 1` se achar "automato 2", ou `= 0` se nao achar.
     *      (Se esquecer, o main continua usando o automato 2 do exemplo anterior!)
     *   6. Adicione TODOS os estados da lista "estados" com `adicionar_estado`, mesmo os
     *      que nao aparecem em nenhuma transicao (senao eles somem).
     *   7. Se o arquivo nao abrir, imprimir erro e retornar 0 SEM alterar `dados`
     *      (dica: leia para um `static ArquivoAutomatos temp` e so copie no final).
     *   8. Sugestao de estrategia: ler o arquivo inteiro para um buffer (fread), achar
     *      a posicao de "automato 1" / "automato 2" com `strstr`, e dentro de cada bloco
     *      achar cada chave e extrair as strings entre aspas ate fechar `}` ou `]`.
     *
     * COMO TESTAR SOZINHO: opcao [11] com `exemplos/exemplo_quadro.txt`, depois [17]
     * para visualizar. Teste tambem `exemplos/exemplo_2_afds.txt` (tem automato 2),
     * `docs/formato_entrada_quadro.txt` e `exemplos/exemplo_variacoes_formato.txt`
     * (este ultimo deve carregar o automato 1 com q0..q2 e o automato 2 com p0, p1).
     */
    (void)dados;
    printf("[TODO - Parte 1] Implementar leitura do arquivo: %s\n", caminho);
    return 0;
}

int exportar_automato_arquivo(const char *caminho, const Automato *af, const char *nome_automato) {
    /* TODO (Parte 1 - Funcionalidade 10):
     * Abrir `caminho` com `fopen(caminho, "w")` e escrever o automato `af`
     * exatamente no formato do quadro (mesmas chaves de docs/formato_entrada_quadro.txt,
     * sem as variacoes que o parser tolera):
     *
     * {
     *   "automato 1": {
     *     "alfabeto": {"a", "b"},
     *     "estados": {"Q0", "Q1"},
     *     "estados-finais": {"Q1"},
     *     "estados-iniciais": {"Q0"},
     *     "transicoes": [
     *       ["Q0", "Q1", "a"],
     *       ["Q1", "Q0", "&"]
     *     ]
     *   }
     * }
     *
     * CUIDADOS:
     *   - Use `nome_automato` como chave (o main passa "automato 1").
     *   - Percorra `af->transicoes[u][s][v]` (normais) E TAMBEM
     *     `af->transicoes_lambda[u][v]` (escrever o simbolo como "&"), senao um
     *     AFN-Lambda exportado perde as transicoes vazias!
     *   - Pode haver mais de 1 estado inicial (AFN): escreva todos.
     *   - Cuidado com a virgula depois do ULTIMO item de cada lista.
     *   - O arquivo exportado deve poder ser lido de volta pela opcao [11].
     *
     * COMO TESTAR SOZINHO: opcao [13] (AFN-Lambda do quadro) -> [10] exportar ->
     * [11] ler o arquivo exportado -> [17] e conferir se ficou igual.
     */
    (void)af;
    (void)nome_automato;
    printf("[TODO - Parte 1 (Item 10)] Implementar exportacao do automato para: %s\n", caminho);
    return 0;
}
