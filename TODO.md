# TODO — Trabalho de LFA

**Resumo:** as **10 funcionalidades estão prontas**, assim como a leitura do arquivo de entrada e a integração final. Este arquivo registra o status, os testes feitos (para refazer depois de qualquer mudança) e os pontos de atenção.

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
| 6 | União | ✅ Feito | [parte4:149](src/parte4_operacoes.c#L149) |
| 7 | Interseção | ✅ Feito | [parte4:153](src/parte4_operacoes.c#L153) |
| 8 | Subtração | ✅ Feito | [parte4:157](src/parte4_operacoes.c#L157) |
| 9 | Complemento | ✅ Feito | [parte4:175](src/parte4_operacoes.c#L175) |
| 10 | Exportar AFs | ✅ Feito | [parte1:605](src/parte1_io_teste.c#L605) e [menu](src/main.c#L233) |
| — | Ler o arquivo de entrada | ✅ Feito | [parte1:450](src/parte1_io_teste.c#L450) |

---

## Testes

Refaça estes testes depois de qualquer mudança no código. Todos passaram na versão atual.

> 💡 **Regra geral:** uma conversão (itens 1 a 4) **nunca** muda as palavras aceitas. Teste as mesmas palavras com `[5]` antes e depois de converter.

### Parte 1 — Entrada e exportação

- [x] **Leitura do arquivo:** `[11]` → escolher cada arquivo de `exemplos/` e `docs/formato_entrada_quadro.txt` → `[17]`. Todos carregam; `exemplo_variacoes_formato.json` sem nenhum `[AVISO]`.
- [x] **Exportar e recarregar:** `[13]` → `[10]` → `[1]` → `teste.json` → `[11]` → escolher `teste.json` → `[17]`. Tem que ficar igual, inclusive a transição `&`.
- [x] **Exportar os dois:** `[12]` → `[10]` → `[4]` → `dois.json` → `[11]` → `dois.json` → `[17]`. Os dois autômatos voltam iguais.

### Parte 2 — Lambda e teste de palavras

- [x] **Fecho-λ:** F(Q0) = {Q0}, F(Q1) = {Q1, Q2}, F(Q2) = {Q2} no exemplo `[13]`. Com `exemplo_ciclo_lambda.json` → `[2]`, não trava.
- [x] **Item 1:** `[14]` → `[1]`. Esperado: novo estado inicial `Q_INI` com λ para Q0 e Q1, que deixam de ser iniciais.
- [x] **Item 2:** `[13]` → `[2]`. Esperado: finais Q1 e Q2; transições Q0-a→Q0, Q0-a→Q1, Q0-a→Q2, Q0-b→Q0 e Q1-b→Q2.
- [x] **Item 5A:** `[13]` → `[5]` → `[1]`. `a` e `ab` aceitas; `&` e `abb` rejeitadas.
- [x] **Item 5B:** `[13]` → `[5]` → `[2]` → `palavras_quadro.txt`. a, ab, aab, bba e abab = `ACEITA`; b = `REJEITADA`.

### Parte 3 — Determinização e minimização

- [x] **Item 3:** `[15]` → `[3]`. Esperado: 3 estados (`{Q0}`, `{Q0,Q1}` e `{Q0,Q2}`), só `{Q0,Q2}` final. Com `palavras_quadro.txt`, antes e depois: ab, aab, abab = ACEITA; a, bba, b = REJEITADA.
- [x] **Item 4:** `[16]` → `[4]`. Esperado: 2 estados, `{A,C}` inicial e `B` final; D some por ser inalcançável. Antes e depois, só aceita palavras que terminam em `a`.

### Parte 4 — Operações entre AFDs

- [x] Carregue `[12]` (automato 1 aceita palavras que terminam em `a`; automato 2, as que terminam em `b`), rode cada operação e depois `[5]` → `[2]` → `palavras_2_afds.txt`. Não precisa recarregar entre as operações.

| Opção | Estados | Finais | Palavras aceitas de `palavras_2_afds.txt` |
| :--- | :--- | :--- | :--- |
| `[6]` União | 3 | (Q1,P0) e (Q0,P1) | todas menos `&` |
| `[7]` Interseção | 3 | nenhum | nenhuma |
| `[8]` Subtração | 3 | só (Q1,P0) | a, aa, ba, aba |
| `[9]` Complemento | 2 | só Q0 | &, b, ab, bb, bab |

### Integração final

- [x] Fluxo completo a partir de arquivo: `[11]` → `[2]` → `[3]` → `[4]` → `[5]` → `[10]` → `[11]` no arquivo exportado → `[5]`. As palavras dão o mesmo resultado em todos os passos.
- [x] `[6]`, `[7]`, `[8]` e `[9]` carregando `exemplos/exemplo_2_afds.json` pelo `[11]`: mesmos resultados da tabela acima.
- [x] Compila sem warnings com `gcc -Wall -Wextra -std=c99 -Iinclude src/*.c -o lfa`, e também com `make`.
- [x] C puro: compila em C99 estrito (`-std=c99 -pedantic-errors`), condição dos +2 pontos.
- [x] README revisado para a entrega.
- [x] Testes automáticos com autômatos aleatórios: as conversões e a minimização não mudam a linguagem e o AFD mínimo é realmente mínimo (2000 autômatos); as operações 6 a 9 aceitam exatamente as palavras certas, inclusive com alfabetos diferentes e AFDs parciais (3000 pares).

### Menu

- [x] Uma letra ou um número inválido no menu principal mostra "Opção inválida" e não fecha o programa.
- [x] Nas listas de arquivos (`[11]` e `[5]` → `[2]`) e nas perguntas do `[5]` e do `[10]`, uma resposta inválida faz o programa perguntar de novo; `[0]` volta ao menu.
- [x] Nas listas, dá para digitar o caminho de um arquivo que não está na lista; se ele não existir, o programa avisa e pergunta de novo.
- [x] O `[10]` pede confirmação antes de sobrescrever um arquivo que já existe.

---

## Pontos de atenção

- **Nomes de estado com mais de 63 caracteres no arquivo de entrada viram estados repetidos** — `adicionar_estado` ([automato_utils.c:16](src/automato_utils.c#L16)).
  - O nome é cortado em 63 caracteres ao ser guardado, mas a busca compara com o nome inteiro, então não encontra o estado já criado. Exemplo testado: um estado de 70 caracteres que aparece em "estados", "estados-iniciais", "estados-finais" e numa transição vira 5 estados.
  - Só acontece com nomes muito longos. As Partes 3 e 4 já evitam o problema nos nomes que elas criam (usam um nome curto quando o nome não cabe).
- **Estado de erro:** as Partes 3 e 4 não completam o AFD com um estado `Q_ERRO` fixo. A minimização e o produto mandam a transição que falta para um estado de erro implícito (que só existe durante o cálculo), e o complemento cria um estado de erro com um nome que ainda não existe (`Q_ERRO`, `Q_ERRO1`...). Assim, um `Q_ERRO` que já exista no autômato (por exemplo, num resultado exportado e recarregado) nunca é reaproveitado por engano.

## Decisões de projeto

- **O resultado das opções 6 a 9 não substitui o automato 1** — [main.c:397](src/main.c#L397).
  - Assim dá para fazer `[6]`, `[7]`, `[8]` e `[9]` em sequência sobre os **mesmos** dois autômatos, sem recarregar o arquivo.
  - O resultado continua disponível para testar palavras (`[5]`) e exportar (`[10]`). O título do `[5]` mostra qual é (ex: `exemplo pronto [12] > [9] complemento`).
  - Consequência: `[9]` seguido de `[4]` minimiza o automato 1 original, não o complemento. Para continuar a partir do resultado, exporte (`[10]`) e carregue o arquivo (`[11]`).
- **λ pode ser escrito como `&`, `L`, `l` ou `lambda`** — `eh_simbolo_lambda` ([automato_utils.c:30](src/automato_utils.c#L30)). O padrão do quadro é `&`, mas as outras formas também são aceitas, caso o arquivo do professor use alguma delas. Por isso, um alfabeto com a letra `l` ou `L` não funciona: ela vira λ. A leitura do arquivo mostra um `[AVISO]` quando isso acontece.
- **Cada letra da palavra é um símbolo.** No teste de palavras (item 5), símbolos com mais de um caractere (ex: `"a1"`) não são reconhecidos.
- **AFDs parciais são aceitos.** O item 3 não cria o estado vazio, o item 4 não acrescenta estado de erro e as operações 6 a 8 não criam pares que nunca chegam a um final. Só o complemento cria um estado de erro, porque nele esse estado vira final.
- **Mais de 64 estados:** se uma conversão ou operação passar desse limite, ela é cancelada com uma mensagem de erro, e o autômato de entrada fica como estava.
- **Exportar só o automato 2:** ele é salvo com a chave `"automato 1"`, para o arquivo poder ser carregado pela opção `[11]` (que exige um automato 1).
