# TODO — Trabalho de LFA

**Resumo:** das 10 funcionalidades, só o item 10 (exportar) está concluído, junto com o parser do arquivo de entrada (Parte 1). O item 5A está parcial: falta só a simulação da palavra. O projeto compila sem warnings e o menu abre, mas as funções ainda são stubs: imprimem `[TODO]` e devolvem o autômato de entrada sem alteração.

## Status das funcionalidades

| # | Funcionalidade | Status | O que acontece hoje | Onde |
| :--- | :--- | :--- | :--- | :--- |
| 1 | AFN múltiplos iniciais → AFN-λ | Não feito | Devolve a entrada | [parte2:14](src/parte2_afn_lambda.c#L14) |
| 2 | AFN-λ → AFN | Não feito | Devolve a entrada, com o λ ainda lá | [parte2:59](src/parte2_afn_lambda.c#L59) |
| 3 | AFN → AFD | Não feito | Devolve a entrada | [parte3:13](src/parte3_afd_min.c#L13) |
| 4 | Minimizar AFD | Não feito | Continua com 4 estados (o esperado são 2) | [parte3:62](src/parte3_afd_min.c#L62) |
| 5A | Teste de palavras (terminal) | **Parcial** | O loop de leitura funciona, mas toda palavra dá `REJEITADA` | [parte2:87](src/parte2_afn_lambda.c#L87) |
| 5B | Teste de palavras (.txt) | Não feito | Não abre o arquivo | [parte2:131](src/parte2_afn_lambda.c#L131) |
| 6 | União | Não feito | Devolve o autômato 1 | [parte4:56](src/parte4_operacoes.c#L56) |
| 7 | Interseção | Não feito | Devolve o autômato 1 | [parte4:65](src/parte4_operacoes.c#L65) |
| 8 | Subtração | Não feito | Devolve o autômato 1 | [parte4:74](src/parte4_operacoes.c#L74) |
| 9 | Complemento | Não feito | Devolve o autômato sem inverter os finais | [parte4:83](src/parte4_operacoes.c#L83) |
| 10 | Exportar AFs | **Feito** | Grava no formato do quadro e o arquivo é lido de volta pela opção 11 | [parte1:536](src/parte1_io_teste.c#L536) |

---

## O que falta

Marque `[x]` quando o teste indicado passar. Os números entre colchetes são opções do menu.

### Parte 1 — Entrada e exportação

Arquivo: [`src/parte1_io_teste.c`](src/parte1_io_teste.c)

- [x] **Parser do arquivo de entrada** — `carregar_automatos_arquivo` ([linha 430](src/parte1_io_teste.c#L430))
  - Não faz parte dos 10 itens, mas sem ele nenhum autômato pode ser carregado de arquivo.
  - Teste: `[11]` com `exemplos/exemplo_quadro.txt` → `[17]`. Repetir com `exemplos/exemplo_2_afds.txt`, que tem `automato 2`.
  - O formato oficial é o do quadro ([foto](docs/formato_entrada_quadro.jpeg), [transcrição](docs/formato_entrada_quadro.txt)). O arquivo do professor pode vir com pequenas variações, então o parser deve compará-las ignorando espaço, hífen, underline e maiúsculas, aceitar `{}` ou `[]` e tolerar `:` faltando e vírgula sobrando.
  - Teste das variações: `[11]` com `exemplos/exemplo_variacoes_formato.txt` → `[17]`. Esperado: automato 1 com q0, q1, q2 e automato 2 com p0, p1.
- [x] **Item 10: Exportar AFs** — `exportar_automato_arquivo` ([linha 536](src/parte1_io_teste.c#L536))
  - Teste: `[13]` → `[10]` → `[11]` no arquivo exportado → `[17]`. Tem que ficar igual ao original, inclusive a transição `&`.

### Parte 2 — Lambda e teste de palavras

Arquivo: [`src/parte2_afn_lambda.c`](src/parte2_afn_lambda.c)

- [ ] **Fecho-λ** — `calcular_fecho_lambda` ([linha 40](src/parte2_afn_lambda.c#L40))
  - Fazer primeiro: os itens 2 e 5 dependem dele.
  - Atenção: hoje devolve só o próprio estado e **não imprime `[TODO]`**, então a falha passa despercebida.
  - Teste: F(Q0) = {Q0}, F(Q1) = {Q1, Q2}, F(Q2) = {Q2} no exemplo `[13]`.
- [ ] **Item 1: AFN múltiplos iniciais → AFN-λ** — `converter_multiplos_iniciais_para_lambda` ([linha 14](src/parte2_afn_lambda.c#L14))
  - Teste: `[14]` → `[1]`. Esperado: novo estado inicial `Q_INI` com λ para Q0 e Q1, que deixam de ser iniciais.
- [ ] **Item 2: AFN-λ → AFN** — `converter_afn_lambda_para_afn` ([linha 59](src/parte2_afn_lambda.c#L59))
  - Teste: `[13]` → `[2]`. Esperado: finais Q1 e Q2; transições Q0-a→Q0, Q0-a→Q1, Q0-a→Q2, Q0-b→Q0 e Q1-b→Q2.
- [ ] **Item 5A: Testar palavras pelo terminal** — `testar_palavra` ([linha 87](src/parte2_afn_lambda.c#L87))
  - O loop de leitura já funciona; hoje toda palavra dá `REJEITADA` porque falta a simulação.
  - Teste: `[13]` → `[5]` → `[1]`. A palavra vazia (`&`) e `abb` devem dar `REJEITADA`.
- [ ] **Item 5B: Testar palavras por arquivo** — `testar_palavras_arquivo` ([linha 131](src/parte2_afn_lambda.c#L131))
  - Teste: `[13]` → `[5]` → `[2]` com `exemplos/palavras_teste.txt`. Esperado: a, ab, aab, bba e abab = `ACEITA`; b = `REJEITADA`.

### Parte 3 — Determinização e minimização

Arquivo: [`src/parte3_afd_min.c`](src/parte3_afd_min.c)

- [ ] **Item 3: AFN → AFD** — `converter_afn_para_afd` ([linha 13](src/parte3_afd_min.c#L13))
  - Teste: `[15]` → `[3]`. Esperado: 3 estados ({Q0}, {Q0,Q1}, {Q0,Q2}), com só {Q0,Q2} final.
- [ ] **Item 4: Minimizar AFD** — `minimizar_afd` ([linha 62](src/parte3_afd_min.c#L62))
  - Teste: `[16]` → `[4]`. Esperado: 2 estados, {A,C} inicial e {B} final. D some por ser inalcançável.

### Parte 4 — Operações entre AFDs

Arquivo: [`src/parte4_operacoes.c`](src/parte4_operacoes.c)

Os itens 6, 7 e 8 usam o mesmo produto cartesiano; muda só a regra do estado final. Teste todos carregando `[12]` antes.

- [ ] **Item 6: União** — `uniao_afd` ([linha 56](src/parte4_operacoes.c#L56))
- [ ] **Item 7: Interseção** — `interseccao_afd` ([linha 65](src/parte4_operacoes.c#L65))
- [ ] **Item 8: Subtração** — `subtracao_afd` ([linha 74](src/parte4_operacoes.c#L74))
- [ ] **Item 9: Complemento** — `complemento_afd` ([linha 83](src/parte4_operacoes.c#L83))

| Opção | Estados esperados | Finais esperados |
| :--- | :--- | :--- |
| `[6]` União | 3 | (Q1,P0) e (Q0,P1) |
| `[7]` Interseção | 3 | nenhum |
| `[8]` Subtração | 3 | só (Q1,P0) |
| `[9]` Complemento | 2 | só Q0 |

### Integração final

- [ ] Rodar o fluxo completo a partir de arquivo: `[11]` → `[2]` → `[3]` → `[4]` → `[5]` → `[10]`.
- [ ] Testar `[6]`, `[7]`, `[8]` e `[9]` com `exemplos/exemplo_2_afds.txt`.
- [ ] Compilar sem warnings com `gcc -Wall -Wextra -std=c99 -Iinclude src/*.c -o lfa`.
- [ ] Confirmar que o código continua em C puro, condição dos +2 pontos.

---

## Bugs no código compartilhado

Estes bugs estão em [`src/automato_utils.c`](src/automato_utils.c) e [`src/main.c`](src/main.c), que não pertencem a nenhuma parte. **O grupo precisa combinar quem corrige.**

- [ ] **Símbolos `l` e `L` viram lambda** — `eh_simbolo_lambda` ([linha 30](src/automato_utils.c#L30))
  - Um alfabeto com essas letras perde o símbolo, e as transições dele viram λ. No teste por terminal, digitar `l` testa a palavra vazia.
  - Correção sugerida: reconhecer só `&`, que é o símbolo usado no quadro.
- [ ] **`Q_ERRO` existente é reaproveitado** — `tornar_afd_total` ([linha 140](src/automato_utils.c#L140))
  - Se o estado já existir e for final, as transições que faltam caem nele e o autômato aceita palavras indevidas. Acontece, por exemplo, ao recarregar um complemento exportado e operar com um alfabeto maior.
  - Correção sugerida: usar um nome de estado que ainda não exista no autômato.
- [ ] **Limite de 64 estados não é sinalizado** — `tornar_afd_total` ([linha 141](src/automato_utils.c#L141))
  - Sem espaço para o estado de erro, a função devolve o AFD incompleto sem avisar, e a Parte 4 assume que sempre existe destino.
  - Correção sugerida: avisar o usuário e interromper a operação.
- [ ] **Nome com 64 caracteres ou mais duplica o estado** — `adicionar_estado` ([linha 16](src/automato_utils.c#L16))
  - A busca compara o nome inteiro com o nome já truncado, então nunca encontra o estado existente. Pode afetar nomes compostos das Partes 3 e 4.
  - Correção sugerida: truncar o nome antes de buscar.
- [ ] **Letra no menu fecha o programa** — `main` ([linha 76](src/main.c#L76))
  - Quando `scanf` falha, o programa sai sem nenhuma mensagem.
  - Correção sugerida: limpar a entrada e mostrar o menu de novo.
- [ ] **Resultado das opções 6 a 9 não vira o autômato atual** — `main` ([linha 132](src/main.c#L132))
  - `[9]` seguido de `[4]` minimiza o autômato original, não o complemento. Visto na leitura do código, sem execução.
  - A decidir: atualizar `dados.automato1` nessas opções, como já fazem as opções 1 a 4.

---

## O que já está pronto

- **Contrato do grupo:** `struct Automato` e protótipos em [`include/automato.h`](include/automato.h).
- **Funções auxiliares** em [`src/automato_utils.c`](src/automato_utils.c): criação de estados, símbolos e transições, além de `eh_afd`, `tornar_afd_total`, `unificar_alfabetos` e `imprimir_automato_terminal`.
- **Menu completo** em [`src/main.c`](src/main.c), com as opções 1 a 17 e o encadeamento automático até AFD (`garantir_afd`).
- **Exemplos embutidos:** opções `[12]` a `[16]`, que permitem testar cada parte sem depender do parser.
- **Arquivos de exemplo** em [`exemplos/`](exemplos/) e fotos do quadro em [`docs/`](docs/).
- **Makefile** e instruções de compilação no [`README.md`](README.md).