# Trabalho Prático de LFA — Manipulação e Operações em Autômatos Finitos

> **Data de entrega:** 19/11  
> **Linguagem:** C puro (**+2 pontos extras**)  
> **Equipe:** 4 integrantes

Programa de terminal que lê autômatos finitos de um arquivo no formato passado em aula, converte entre AFN-λ, AFN e AFD, minimiza, testa palavras, faz operações entre autômatos e exporta o resultado.

---

## 📋 As 10 funcionalidades

Todas as funcionalidades pedidas em aula (fotos na pasta [`docs/`](docs/)) estão implementadas:

| # | Funcionalidade | Como funciona | Opção do menu |
| :--- | :--- | :--- | :--- |
| 1 | AFN com múltiplos iniciais → AFN-λ | Cria um novo estado inicial `Q_INI` com transições λ para cada antigo inicial. | `[1]` |
| 2 | AFN-λ → AFN | Remove as transições λ usando o fecho-λ: δ'(q, s) = fecho(δ(fecho(q), s)); q vira final se o fecho dele tiver um final. | `[2]` |
| 3 | AFN → AFD | Construção de subconjuntos: cada estado do AFD é um conjunto de estados do AFN, ex: `{Q0,Q1}`. Só os conjuntos alcançáveis são criados. | `[3]` |
| 4 | Minimizar AFD | Remove os estados inalcançáveis e junta os equivalentes pela tabela de distinção (Myhill-Nerode). | `[4]` |
| 5 | Testar palavras | Simula a palavra acompanhando o conjunto de estados ativos (funciona em AFD, AFN e AFN-λ). **5A** pelo terminal, **5B** por arquivo `.txt`. | `[5]` |
| 6 | União (2 AFDs) | Produto cartesiano: par final se **um dos dois** for final. | `[6]` |
| 7 | Interseção (2 AFDs) | Produto cartesiano: par final se **os dois** forem finais. | `[7]` |
| 8 | Subtração (2 AFDs) | Produto cartesiano: par final se o do automato 1 for final **e** o do automato 2 **não**. | `[8]` |
| 9 | Complemento (1 AFD) | Completa o AFD com um estado de erro e inverte os estados finais. | `[9]` |
| 10 | Exportar AFs | Salva no mesmo formato do arquivo de entrada: o último resultado, o automato 1, o automato 2 ou os dois. | `[10]` |

As opções que precisam de AFD (4, 6, 7, 8 e 9) convertem o autômato sozinhas antes de operar, aplicando os itens 1, 2 e 3 quando necessário.

<p align="center">
  <img src="docs/requisitos_quadro.jpeg" width="45%" alt="Requisitos do quadro" />
  <img src="docs/formato_entrada_quadro.jpeg" width="45%" alt="Formato de entrada do quadro" />
</p>

---

## 🛠️ Como compilar e rodar

É preciso ter o `gcc` instalado (no Windows, o MinGW). Na pasta do projeto:

```bash
gcc -Wall -Wextra -std=c99 -Iinclude src/*.c -o lfa
```

*(Ou rode `make`, se tiver o Make instalado.)* A compilação não mostra nenhum warning.

Para executar:

```bash
# Windows (PowerShell / CMD):
.\lfa.exe

# Linux / Git Bash:
./lfa
```

Também dá para já abrir com um arquivo carregado: `.\lfa.exe exemplos/exemplo_quadro.json`.

> ⚠️ Use o **gcc**. A lista de arquivos do menu usa `dirent.h`, que não existe no compilador do Visual Studio (MSVC).

---

## 🖥️ Como usar

### Automato 1 e automato 2

O programa guarda **até 2 autômatos**, como pede o formato do quadro:

- **automato 1** é o principal e obrigatório. As opções que usam um só autômato (1, 2, 3, 4, 9) trabalham com ele.
- **automato 2** é opcional e só serve como **segundo operando** da união (6), interseção (7) e subtração (8). Na subtração, o programa sempre calcula **automato 1 − automato 2**.

### O menu

| Opções | O que fazem |
| :--- | :--- |
| `[1]` a `[4]` | Conversões e minimização. **O resultado substitui o automato 1**, então dá para encadear: `[2]` → `[3]` → `[4]`. |
| `[5]` | Testa palavras no **último resultado**. Antes, mostra o autômato que será usado e de onde ele veio. Depois pergunta o modo: `[1]` terminal, `[2]` arquivo ou `[0]` voltar. |
| `[6]` a `[9]` | Operações entre AFDs. O resultado vira o último resultado, mas **não** substitui o automato 1: dá para fazer as quatro operações em sequência sobre os mesmos dois autômatos. |
| `[10]` | Exporta. Pergunta o que salvar (último resultado, automato 1, automato 2 ou os dois no mesmo arquivo) e o nome do arquivo. Se o arquivo já existir, pede confirmação antes de sobrescrever. |
| `[11]` | Carrega um arquivo de autômato. |
| `[12]` a `[16]` | Carregam **exemplos prontos**, embutidos no código. |
| `[17]` | Mostra o automato 1 e o automato 2 atuais. |
| `[0]` | Sai do programa. |

Detalhes do uso:

- **Escolha de arquivos pela lista:** nas opções `[11]` e `[5]` → `[2]`, o programa lista os arquivos disponíveis. Você digita o **número** do arquivo, ou o **caminho** de outro arquivo; `[0]` volta ao menu.
  - `[11]` lista os arquivos de autômato em `exemplos/`, `docs/` e na pasta do projeto (onde ficam os arquivos exportados).
  - `[5]` lista os arquivos de palavras em `exemplos/palavras/` e na pasta do projeto.
- **Respostas inválidas:** uma letra ou um número fora das opções nunca fecha o programa. No menu principal, aparece "Opção inválida" e o menu volta; nas outras perguntas, o programa pergunta de novo.
- **Histórico:** o título do `[5]` e o menu do `[10]` mostram a origem do autômato e as operações já aplicadas. Ex: `exemplos/exemplo_quadro.json > [2] AFN-Lambda p/ AFN > [3] AFN p/ AFD`.
- **Teste pelo terminal:** digite uma palavra por vez; `&` é a palavra vazia e `sair` volta ao menu.
- A tela é limpa depois de cada opção escolhida no menu.

### Exemplos de uso

**Converter e testar** (autômato do quadro):
1. `[11]` → escolha `exemplos/exemplo_quadro.json`
2. `[2]` → `[3]` → `[4]` (AFN-λ → AFN → AFD → AFD mínimo)
3. `[5]` → `[2]` → escolha `exemplos/palavras/palavras_quadro.txt`. Resultado: a, ab, aab, bba e abab aceitas; b rejeitada (o autômato aceita palavras que terminam em `a` ou em `ab`).
4. `[10]` → `[1]` → digite `resultado.json`

**Operações entre dois AFDs:**
1. `[11]` → escolha `exemplos/exemplo_2_afds.json` (automato 1 aceita palavras que terminam em `a`; automato 2, as que terminam em `b`)
2. `[6]`, depois `[5]` → `[2]` → `palavras_2_afds.txt`. Repita com `[7]`, `[8]` e `[9]`, sem precisar recarregar.

| Operação | Palavras aceitas de `palavras_2_afds.txt` |
| :--- | :--- |
| `[6]` União | todas menos `&` |
| `[7]` Interseção | nenhuma |
| `[8]` Subtração | a, aa, ba, aba |
| `[9]` Complemento | &, b, ab, bb, bab |

---

## 📄 Formatos de arquivo

### Arquivo de autômato (`.json` ou `.txt`)

Baseado no formato do quadro ([foto](docs/formato_entrada_quadro.jpeg) e [transcrição](docs/formato_entrada_quadro.txt)):

```json
{
  "automato 1": {
    "alfabeto": ["a", "b"],
    "estados": ["Q0", "Q1", "Q2"],
    "estados-finais": ["Q2"],
    "estados-iniciais": ["Q0"],
    "transicoes": [
      ["Q0", "Q0", "a"],
      ["Q1", "Q2", "&"]
    ]
  },
  "automato 2": { ... }
}
```

- Cada transição é `["origem", "destino", "simbolo"]`.
- **`&` é a transição vazia (λ).** `L`, `l` e `lambda` também valem como λ.
- O `"automato 2"` é opcional, e as chaves podem vir em qualquer ordem.

A leitura aceita tanto o formato exato do quadro quanto variações de JSON de outros grupos:
- `"automato 1"`, `"automato1"`, `"Autômato 1"`, `"estados-finais"`, `"estados finais"`, `"estados_finais"`, `"estados-iniciais"` e `"estado-inicial"` são aceitos;
- listas com `{ }` (como no quadro) ou `[ ]` (JSON padrão) são aceitas, assim como um valor único sem colchetes (ex: `"estado-inicial": "q0"`);
- `:` faltando, vírgula sobrando e nomes sem aspas são tolerados;
- arquivos salvos pelo Bloco de Notas (com BOM ou em Latin-1) são aceitos.

Se algo estiver errado no arquivo, como um estado usado sem ter sido declarado, o programa mostra um `[AVISO]` com o número da linha. Se o arquivo não puder ser lido, os autômatos que já estavam carregados continuam como estavam.

O arquivo exportado pela opção `[10]` gera JSON válido e pode ser carregado de volta pela opção `[11]`.

### Arquivo de palavras (`.txt`)

Uma palavra por linha. Use `&` para a palavra vazia. Linhas em branco são ignoradas.

```text
a
ab
&
```

---

## 📁 Exemplos incluídos

| Arquivo de autômato | O que tem | Palavras para testar |
| :--- | :--- | :--- |
| [`exemplo_quadro.json`](exemplos/exemplo_quadro.json) | O AFN-λ passado no quadro | [`palavras_quadro.txt`](exemplos/palavras/palavras_quadro.txt) e [`palavras_quadro_formatacao.txt`](exemplos/palavras/palavras_quadro_formatacao.txt) (linha em branco, espaços e quebra de linha do Windows) |
| [`exemplo_multiplos_iniciais.json`](exemplos/exemplo_multiplos_iniciais.json) | AFN com 2 estados iniciais | [`palavras_multiplos_iniciais.txt`](exemplos/palavras/palavras_multiplos_iniciais.txt) |
| [`exemplo_2_afds.json`](exemplos/exemplo_2_afds.json) | Dois AFDs, para as operações 6 a 9 | [`palavras_2_afds.txt`](exemplos/palavras/palavras_2_afds.txt) |
| [`exemplo_alfabetos_diferentes.json`](exemplos/exemplo_alfabetos_diferentes.json) | Dois AFDs com alfabetos diferentes: `a*` (alfabeto `{a}`) e `b*` (alfabeto `{b}`) | — (testar pelo terminal) |
| [`exemplo_ciclo_lambda.json`](exemplos/exemplo_ciclo_lambda.json) | Ciclo de transições λ (Q0→Q1→Q2→Q0) | — (aceita qualquer sequência de `a`) |
| [`exemplo_variacoes_formato.json`](exemplos/exemplo_variacoes_formato.json) | Variações de escrita do formato (`{}` do quadro, `[]` e `"estado-inicial": "p0"`) | — |

As opções `[12]` a `[16]` carregam exemplos embutidos no código: 2 AFDs, o AFN-λ do quadro, um AFN com 2 iniciais, um AFN sem λ e um AFD não mínimo.

---

## ⚙️ Decisões e limitações

- **Limites:** até 64 estados, 32 símbolos e nomes de até 63 caracteres por autômato. Se uma conversão ou operação passar de 64 estados, ela é cancelada com uma mensagem de erro.
- **λ pode ser escrito como `&`, `L`, `l` ou `lambda`.** Por isso, um alfabeto com a letra `l` ou `L` não funciona (o programa mostra um aviso).
- **Cada letra da palavra é um símbolo** no teste de palavras: símbolos com mais de um caractere (ex: `"a1"`) não são reconhecidos.
- **AFDs parciais são aceitos.** As conversões não criam o estado vazio nem estados de erro desnecessários; só o complemento cria um estado de erro, porque nele esse estado vira final.
- **Nomes dos estados:** o item 3 usa o conjunto (`{Q0,Q1}`); o item 4 mantém o nome de um estado sozinho e junta os equivalentes (`{A,C}`); as operações 6 a 8 usam o par (`(Q1,P0)`), com `ERRO` quando um dos autômatos não tem transição.
- **As opções 6 a 9 não substituem o automato 1.** Para continuar trabalhando em cima do resultado (por exemplo, minimizar uma união), exporte com `[10]` e carregue com `[11]`.

---

## 🗂️ Organização do código

```text
Trabalho-LFA/
 ├── include/
 │    └── automato.h           # Struct Automato e protótipos de todas as funções
 ├── src/
 │    ├── main.c               # Menu interativo
 │    ├── automato_utils.c     # Funções auxiliares (estados, símbolos, transições, impressão, exemplos)
 │    ├── parte1_io_teste.c    # Leitura do arquivo de entrada e exportação (10)
 │    ├── parte2_afn_lambda.c  # Múltiplos iniciais (1), fecho-λ e AFN-λ -> AFN (2), testar palavras (5)
 │    ├── parte3_afd_min.c     # AFN -> AFD (3) e minimização (4)
 │    └── parte4_operacoes.c   # União (6), interseção (7), subtração (8) e complemento (9)
 ├── exemplos/                 # Arquivos de autômato
 │    └── palavras/            # Arquivos de palavras
 ├── docs/                     # Fotos do quadro e transcrições
 ├── TODO.md                   # Status, testes feitos e pontos de atenção
 └── Makefile
```

Todo autômato é guardado na `struct Automato` ([`include/automato.h`](include/automato.h)):

```c
typedef struct {
    char estados[MAX_ESTADOS][MAX_NOME];      // estados[i] = nome do estado i
    int qtd_estados;
    char alfabeto[MAX_SIMBOLOS][MAX_NOME];    // alfabeto[s] = símbolo s
    int qtd_simbolos;
    unsigned char eh_inicial[MAX_ESTADOS];    // 1 se o estado i é inicial
    unsigned char eh_final[MAX_ESTADOS];      // 1 se o estado i é final
    unsigned char transicoes[MAX_ESTADOS][MAX_SIMBOLOS][MAX_ESTADOS]; // [origem][simbolo][destino]
    unsigned char transicoes_lambda[MAX_ESTADOS][MAX_ESTADOS];        // [origem][destino]
    int possui_lambda;
} Automato;
```

A explicação de cada algoritmo está no comentário acima da função correspondente.

---

## 👥 Para o grupo

O trabalho foi dividido em 4 partes, uma por integrante, cada uma no seu arquivo `src/parteX_....c`. As quatro estão prontas. O [`TODO.md`](TODO.md) tem o status de cada item, os testes feitos com os resultados esperados e os pontos de atenção.

Antes de mexer no código, atualize a `main`:

```bash
git checkout main
git pull
```

Depois de qualquer mudança, compile com o comando acima (não pode ter warning) e refaça os testes do [`TODO.md`](TODO.md).

---

## 🌿 Fluxo no Git para o grupo

1. **Clonar o repositório** (só na primeira vez):
   ```bash
   git clone https://github.com/HeitorHenriqueZ/Trabalho-LFA.git
   cd Trabalho-LFA
   ```
2. **Atualizar a `main` antes de começar**, para pegar o que os colegas já subiram:
   ```bash
   git checkout main
   git pull
   ```
3. **Criar a sua branch:**
   * Parte 4: `git checkout -b feat/parte4-operacoes`
4. **Programar só no seu arquivo `src/parteX_....c`**, compilar e testar pelo menu.
5. **Subir as alterações:**
   ```bash
   git add src/parteX_....c
   git commit -m "Implementar Parte X"
   git push -u origin nome-da-sua-branch
   ```
6. Abrir um **Pull Request** no GitHub para juntar na `main`.