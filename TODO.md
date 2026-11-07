# TODO — Trabalho de LFA

**Resumo:** das 10 funcionalidades, estão prontos os itens **1, 2, 3, 4, 5 (A e B) e 10**, além da leitura do arquivo de entrada (Partes 1, 2 e 3). Faltam os itens **6, 7, 8 e 9** (Parte 4). Hoje essas funções só imprimem `[TODO]` e devolvem o autômato sem alteração.

Os números entre colchetes, como `[13]`, são opções do menu. Para compilar e usar o programa, veja o [`README.md`](README.md).

## Status das funcionalidades

| # | Funcionalidade | Status | Onde |
| :--- | :--- | :--- | :--- |
| 1 | AFN com múltiplos iniciais → AFN-λ | ✅ Feito | [parte2:23](src/parte2_afn_lambda.c#L23) |
| 2 | AFN-λ → AFN | ✅ Feito | [parte2:108](src/parte2_afn_lambda.c#L108) |
| 3 | AFN → AFD | ✅ Feito | [parte3:88](src/parte3_afd_min.c#L88) |
| 4 | Minimizar AFD | ✅ Feito | [parte3:172](src/parte3_afd_min.c#L172) |
| 5A | Testar palavras pelo terminal | ✅ Feito | [parte2:163](src/parte2_afn_lambda.c#L163) |
| 5B | Testar palavras por arquivo `.txt` | ✅ Feito | [parte2:215](src/parte2_afn_lambda.c#L215) |
| 6 | União | ⏳ A fazer | [parte4:56](src/parte4_operacoes.c#L56) |
| 7 | Interseção | ⏳ A fazer | [parte4:65](src/parte4_operacoes.c#L65) |
| 8 | Subtração | ⏳ A fazer | [parte4:74](src/parte4_operacoes.c#L74) |
| 9 | Complemento | ⏳ A fazer | [parte4:83](src/parte4_operacoes.c#L83) |
| 10 | Exportar AFs | ✅ Feito | [parte1:536](src/parte1_io_teste.c#L536) |
| — | Ler o arquivo de entrada | ✅ Feito | [parte1:430](src/parte1_io_teste.c#L430) |

---

## O que falta

Marque `[x]` quando o teste indicado passar.

> 💡 **Teste extra para a Parte 4:** use a opção `[5]`, que já funciona, para conferir quais palavras o resultado de cada operação aceita.

### Parte 3 — Determinização e minimização ✅

Arquivo: [`src/parte3_afd_min.c`](src/parte3_afd_min.c). A explicação de cada algoritmo está no comentário acima da função.

- [x] **Item 3: AFN → AFD** — `converter_afn_para_afd` ([linha 88](src/parte3_afd_min.c#L88))
  - Teste: `[15]` → `[3]`. Esperado: 3 estados ({Q0}, {Q0,Q1} e {Q0,Q2}), só {Q0,Q2} final.
  - Conferir com palavras: `[15]` → `[5]` → `[2]` → `palavras_quadro.txt` e depois `[15]` → `[3]` → `[5]` → `[2]` → `palavras_quadro.txt`. Os dois devem dar: ab, aab, abab = ACEITA; a, bba, b = REJEITADA (o autômato aceita palavras que terminam em `ab`).
- [x] **Item 4: Minimizar AFD** — `minimizar_afd` ([linha 172](src/parte3_afd_min.c#L172))
  - Teste: `[16]` → `[4]`. Esperado: 2 estados, `{A,C}` inicial e `B` final. D some por ser inalcançável.
  - Conferir com palavras: `[16]` → `[5]` → `[1]` e `[16]` → `[4]` → `[5]` → `[1]`. Os dois devem aceitar só palavras que terminam em `a` (ex: `a`, `ba` aceitas; `&`, `b`, `ab` rejeitadas).
- Como funciona:
  - O item 3 dá a cada estado do AFD o nome do conjunto de estados do AFN que ele representa (ex: `{Q0,Q1}`). Também funciona com λ e com vários iniciais. Se o AFD passar de 64 estados, a conversão é cancelada com um aviso.
  - O item 4 não usa `tornar_afd_total`: as transições que faltam vão para um estado de erro **implícito**, que não aparece no resultado. Um AFD parcial continua parcial; um estado de erro que já existia no AFD de entrada continua no resultado.
  - Um estado que não foi juntado com nenhum outro mantém o nome; um grupo de estados equivalentes vira `{A,C}`.

### Parte 4 — Operações entre AFDs

Arquivo: [`src/parte4_operacoes.c`](src/parte4_operacoes.c). Os itens 6, 7 e 8 usam o **mesmo produto cartesiano**; só muda a regra que define os estados finais. O passo a passo está no comentário do começo do arquivo.

- [ ] **Item 6: União** — `uniao_afd` ([linha 56](src/parte4_operacoes.c#L56))
- [ ] **Item 7: Interseção** — `interseccao_afd` ([linha 65](src/parte4_operacoes.c#L65))
- [ ] **Item 8: Subtração** — `subtracao_afd` ([linha 74](src/parte4_operacoes.c#L74))
- [ ] **Item 9: Complemento** — `complemento_afd` ([linha 83](src/parte4_operacoes.c#L83))

Teste: carregue `[12]` (automato 1 aceita palavras que terminam em `a`; automato 2, as que terminam em `b`), rode a operação e depois `[5]` → `[2]` → `palavras_2_afds.txt`. Não precisa recarregar entre uma operação e outra: as opções 6 a 9 sempre usam os dois autômatos originais (veja "Decisões de projeto").

| Opção | Estados | Finais | Palavras aceitas de `palavras_2_afds.txt` |
| :--- | :--- | :--- | :--- |
| `[6]` União | 3 | (Q1,P0) e (Q0,P1) | todas menos `&` |
| `[7]` Interseção | 3 | nenhum | nenhuma |
| `[8]` Subtração | 3 | só (Q1,P0) | a, aa, ba, aba |
| `[9]` Complemento | 2 | só Q0 | &, b, ab, bb, bab |

### Integração final

- [ ] Rodar o fluxo completo a partir de arquivo: `[11]` → `[2]` → `[3]` → `[4]` → `[5]` → `[10]`.
- [ ] Testar `[6]`, `[7]`, `[8]` e `[9]` carregando `exemplos/exemplo_2_afds.txt` pelo `[11]`.
- [ ] Compilar sem warnings com `gcc -Wall -Wextra -std=c99 -Iinclude src/*.c -o lfa`.
- [ ] Confirmar que o código continua em C puro, condição dos +2 pontos.
- [ ] Revisar o README para a entrega (tirar a parte de divisão de tarefas, se for o caso).

---

## Pontos de atenção no código compartilhado

Estes pontos estão em [`src/automato_utils.c`](src/automato_utils.c) e [`src/main.c`](src/main.c), que são usados por todos. **Não são urgentes:** só aparecem em casos raros. Se alguém for mexer, combine antes com o grupo.

- **Estado de erro com nome repetido** — `tornar_afd_total` ([linha 140](src/automato_utils.c#L140)). Afeta a Parte 4 (a Parte 3 não usa essa função).
  - A função sempre cria o estado com o nome `"Q_ERRO"`. Se o autômato **já tiver** um estado com esse nome (por exemplo, ao recarregar um resultado exportado), ela reaproveita esse estado. Se ele for final, o autômato passa a aceitar palavras que não deveria.
- **Limite de 64 estados não é avisado** — `tornar_afd_total` ([linha 115](src/automato_utils.c#L115)). Afeta a Parte 4.
  - Se o autômato já tiver 64 estados, não há espaço para o estado de erro, e a função devolve o AFD incompleto sem avisar. A Parte 4 assume que todo estado tem transição para todo símbolo.
  - O produto cartesiano pode passar de 64 estados (ex: 9 × 9 = 81). Sempre verifique se `adicionar_estado` retornou `-1`.
- **Nomes com 64 caracteres ou mais viram estados duplicados** — `adicionar_estado` ([linha 16](src/automato_utils.c#L16)). Afeta a Parte 4.
  - O nome é cortado em 63 caracteres ao ser guardado, mas a busca compara com o nome inteiro, então não encontra o estado já criado. Nomes compostos como `"(Q0,P1)"` podem chegar nesse tamanho. Use nomes curtos e únicos, ou corte o nome antes de chamar `adicionar_estado`. A Parte 3 já trata isso: se o nome não couber, usa `S0`, `S1`...
- **Letra no menu principal fecha o programa** — `main` ([linha 242](src/main.c#L242)).
  - Se você digitar uma letra em vez do número da opção, o programa fecha sem mensagem. (Na pergunta do modo do `[5]` isso já foi resolvido: o programa pergunta de novo.)

## Decisões de projeto

- **O resultado das opções 6 a 9 não substitui o automato 1** — `main` ([linha 321](src/main.c#L321)). Decidido: fica assim.
  - Assim dá para fazer `[6]`, `[7]`, `[8]` e `[9]` em sequência sobre os **mesmos** dois autômatos, sem recarregar o arquivo. É o caso mais comum na demonstração.
  - O resultado continua disponível para testar palavras (`[5]`) e exportar (`[10]`). O título do `[5]` mostra qual é (ex: `exemplo pronto [12] > [9] complemento`).
  - Consequência: não dá para continuar a partir do resultado. Ex: `[9]` seguido de `[4]` minimiza o automato 1 original, não o complemento. Para isso, exporte o resultado (`[10]`) e carregue o arquivo (`[11]`).

- **λ pode ser escrito como `&`, `L`, `l` ou `lambda`** — `eh_simbolo_lambda` ([linha 30](src/automato_utils.c#L30)). O padrão do quadro é `&`, mas as outras formas também são aceitas, caso o arquivo do professor use alguma delas. Por isso, um alfabeto com a letra `l` ou `L` não funciona: ela vira λ. A leitura do arquivo mostra um `[AVISO]` quando isso acontece.
- **Cada letra da palavra é um símbolo.** No teste de palavras (item 5), símbolos com mais de um caractere (ex: `"a1"`) não são reconhecidos.

---

## O que já está pronto

- **Contrato do grupo:** `struct Automato` e protótipos em [`include/automato.h`](include/automato.h).
- **Funções auxiliares** em [`src/automato_utils.c`](src/automato_utils.c), descritas no README.
- **Menu** em [`src/main.c`](src/main.c), com as opções 1 a 17, a escolha de arquivos pela lista, a tela limpa a cada opção, o histórico do autômato no `[5]` e a pergunta do modo do `[5]` (`[1]` terminal, `[2]` arquivo, `[0]` voltar), que pergunta de novo se a resposta for inválida. As opções 4 e 6 a 9 já convertem o autômato para AFD sozinhas antes de operar (`garantir_afd`).
- **Parte 1:** leitura do arquivo de entrada, tolerante às variações de escrita, e exportação (item 10).
- **Parte 2:** fecho-λ e itens 1, 2 e 5.
- **Parte 3:** itens 3 e 4.
- **Exemplos prontos** nas opções `[12]` a `[16]`, para testar cada parte sem arquivo.
- **Arquivos de exemplo** em [`exemplos/`](exemplos/) (autômatos) e [`exemplos/palavras/`](exemplos/palavras/) (palavras), e fotos do quadro em [`docs/`](docs/).
