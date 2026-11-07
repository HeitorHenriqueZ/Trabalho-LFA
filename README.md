# Trabalho Prático de LFA — Manipulação e Operações em Autômatos Finitos

> **Data de Entrega:** 19/11  
> **Linguagem:** C Puro (**+2 pontos extras**)  
> **Equipe:** 4 integrantes

---

## 📋 As 10 Funcionalidades do Programa

Conforme especificado em aula (fotos na pasta [`docs/`](docs/)), o sistema deve possuir as seguintes **10 funcionalidades**:

1. **Converter AFN com múltiplos estados iniciais para AFN-$\lambda$**
2. **Converter AFN-$\lambda$ para AFN** *(remoção de transições vazias via Fecho-$\lambda$)*
3. **Converter AFN para AFD** *(Construção de Subconjuntos)*
4. **Minimizar AFD** *(remoção de inalcançáveis + estados equivalentes)*
5. **Testar palavras**
   * **5A.** Por terminal
   * **5B.** Por arquivo `.txt`
6. **Realizar União de autômatos** *(2 AFDs: `automato 1` $\cup$ `automato 2`)*
7. **Realizar Intersecção de autômatos** *(2 AFDs: `automato 1` $\cap$ `automato 2`)*
8. **Realizar Subtração de autômatos** *(2 AFDs: `automato 1` $-$ `automato 2`)*
9. **Realizar Complemento de autômato** *(1 AFD: $\overline{\text{automato 1}}$)*
10. **Exportar AFs** *(salvar o autômato resultante no mesmo formato do arquivo de entrada)*

<p align="center">
  <img src="docs/requisitos_quadro.jpeg" width="45%" alt="Requisitos do Quadro" />
  <img src="docs/formato_entrada_quadro.jpeg" width="45%" alt="Formato de Entrada do Quadro" />
</p>

---

## 👥 Divisão do Trabalho (4 Integrantes — Carga Equilibrada e Zero Conflito)

Para que todo mundo consiga programar ao mesmo tempo **sem dar conflito de merge**, **sem precisar esperar o colega terminar** e com **carga de trabalho equilibrada**, o projeto foi dividido em **4 arquivos `.c` independentes** (um para cada integrante), todos baseados no mesmo cabeçalho [`include/automato.h`](include/automato.h):

| Parte | Arquivo para Editar | Funcionalidades | Como testar sem depender dos outros? |
| :--- | :--- | :--- | :--- |
| **Parte 1** | [`src/parte1_io_teste.c`](src/parte1_io_teste.c) | • Parser do arquivo de entrada (`automato 1` e `automato 2`)<br>• **Item 10:** Exportar autômato para arquivo | `[11]` lendo [`exemplo_quadro.txt`](exemplos/exemplo_quadro.txt) e [`exemplo_2_afds.txt`](exemplos/exemplo_2_afds.txt) → `[17]` para conferir.<br>Exportar: `[13]` → `[10]` → `[11]` no arquivo exportado → tem que ficar igual. |
| **Parte 2** | [`src/parte2_afn_lambda.c`](src/parte2_afn_lambda.c) | • **Item 1:** Converter AFN (múltiplos iniciais) $\to$ AFN-$\lambda$<br>• **Item 2:** Calcular Fecho-$\lambda$ e converter AFN-$\lambda$ $\to$ AFN<br>• **Item 5:** Testar palavras (Terminal e `.txt`) usando Fecho-$\lambda$ | Item 1: `[14]` → `[1]`<br>Item 2: `[13]` → `[2]`<br>Item 5: `[13]` → `[5]` com [`palavras_teste.txt`](exemplos/palavras_teste.txt) |
| **Parte 3** | [`src/parte3_afd_min.c`](src/parte3_afd_min.c) | • **Item 3:** Converter AFN $\to$ AFD (Construção de subconjuntos)<br>• **Item 4:** Minimizar AFD | Item 3: `[15]` (AFN sem λ) → `[3]`<br>Item 4: `[16]` (AFD não mínimo) → `[4]` |
| **Parte 4** | [`src/parte4_operacoes.c`](src/parte4_operacoes.c) | • **Item 6:** União (2 AFDs)<br>• **Item 7:** Intersecção (2 AFDs)<br>• **Item 8:** Subtração (2 AFDs)<br>• **Item 9:** Complemento (1 AFD) | `[12]` (2 AFDs prontos) → `[6]`, `[7]`, `[8]` e `[9]` |

> 💡 **Resultado esperado de cada teste:** está escrito no bloco `COMO TESTAR SOZINHO` dentro do TODO de cada função, e nos comentários de cada `carregar_exemplo_...` em [`src/automato_utils.c`](src/automato_utils.c). Assim cada um sabe se acertou sem precisar do código dos colegas.

> ⚠️ **Regra de Ouro:** Cada integrante deve editar **apenas o seu próprio arquivo `src/parteX_....c`**. Ninguém deve alterar os nomes dos campos da `struct Automato` em [`include/automato.h`](include/automato.h) sem combinar antes com o grupo.

> ⚠️ **Pilha (memória):** cada `Automato` ocupa ~138 KB. **Não declare vários `Automato` locais** numa mesma função — use `static Automato x;` dentro da função (as dicas de cada TODO já mostram onde).

---

## 🗂️ Estrutura de Pastas do Repositório

```text
Trabalho-LFA/
 ├── include/
 │    └── automato.h               # Struct Automato + protótipos das 10 funcionalidades
 ├── src/
 │    ├── main.c                   # Menu interativo (Opções 1 a 10 + carga rápida de exemplos)
 │    ├── automato_utils.c         # Funções auxiliares PRONTAS (tornar_afd_total, unificar_alfabetos, etc.)
 │    ├── parte1_io_teste.c        # [INTEGRANTE 1] Parser JSON e Exportar AF (10)
 │    ├── parte2_afn_lambda.c      # [INTEGRANTE 2] Múltiplos iniciais (1), AFN-Lambda -> AFN (2) e Testar Palavras (5)
 │    ├── parte3_afd_min.c         # [INTEGRANTE 3] AFN -> AFD (3) e Minimizar AFD (4)
 │    └── parte4_operacoes.c       # [INTEGRANTE 4] União (6), Intersecção (7), Subtração (8) e Complemento (9)
 ├── exemplos/
 │    ├── exemplo_quadro.txt             # Exemplo exato passado pelo professor no quadro
 │    ├── exemplo_multiplos_iniciais.txt # Exemplo com 2 estados iniciais para testar Parte 2
 │    ├── exemplo_2_afds.txt             # Dois AFDs prontos para testar Parte 4
 │    ├── exemplo_variacoes_formato.txt  # Variações de escrita do formato (testar a tolerância do parser)
 │    └── palavras_teste.txt             # Lista de palavras para testar o Item 5B
 ├── docs/                         # Fotos do quadro com a especificação
 └── Makefile
```

---

## 🧠 Como usar a `struct Automato` e as Funções Auxiliares Prontas

No arquivo [`include/automato.h`](include/automato.h), todo autômato é representado por:

```c
typedef struct {
    char estados[MAX_ESTADOS][MAX_NOME];   // Ex: estados[0] = "Q0", estados[1] = "Q1"
    int qtd_estados;

    char alfabeto[MAX_SIMBOLOS][MAX_NOME]; // Ex: alfabeto[0] = "a", alfabeto[1] = "b"
    int qtd_simbolos;

    unsigned char eh_inicial[MAX_ESTADOS]; // 1 se o estado i for inicial, 0 se não
    unsigned char eh_final[MAX_ESTADOS];   // 1 se o estado i for final, 0 se não

    // transicoes[origem][simbolo][destino] == 1 se existe transição de `origem` com `simbolo` para `destino`
    unsigned char transicoes[MAX_ESTADOS][MAX_SIMBOLOS][MAX_ESTADOS];

    // transicoes_lambda[origem][destino] == 1 se existe transição vazia (&) de `origem` para `destino`
    unsigned char transicoes_lambda[MAX_ESTADOS][MAX_ESTADOS];
    int possui_lambda;
} Automato;
```

No arquivo [`src/automato_utils.c`](src/automato_utils.c), **já estão implementadas e prontas para uso por todas as partes** as seguintes funções:
* `inicializar_automato(&af)` — zera toda a estrutura de um autômato novo.
* `adicionar_estado(&af, "Q0")` — adiciona um estado (se ainda não existir) e retorna o índice numérico dele (`0`, `1`, ...).
* `buscar_estado(&af, "Q0")` — retorna o índice numérico do estado ou `-1` se não existir.
* `adicionar_simbolo(&af, "a")` — adiciona um símbolo ao alfabeto e retorna o índice dele.
* `adicionar_transicao(&af, "Q0", "Q1", "a")` — cria transição normal ou transição $\lambda$ (se passar `"&"`).
* `eh_afd(&af)` — verifica se o autômato já é um AFD determinístico válido.
* `tornar_afd_total(&afd)` — adiciona um estado poço `"Q_ERRO"` caso falte alguma transição (pronto para uso nas **Partes 3 e 4**!).
* `unificar_alfabetos(&af1, &af2)` — garante que dois autômatos tenham exatamente os mesmos símbolos nos mesmos índices antes do Produto Cartesiano da **Parte 4**.
* `imprimir_automato_terminal(&af, "TITULO")` — imprime o autômato formatado no terminal para debug.

Dentro de cada arquivo `src/parteX_....c` já deixamos um **passo a passo comentado (`TODO`)** explicando a lógica exata de cada função!

---

## 🛠️ Como Compilar e Rodar

Você precisa apenas do `gcc` instalado. Na raiz do projeto, rode:

```bash
gcc -Wall -Wextra -std=c99 -Iinclude src/*.c -o lfa
```
*(Ou simplesmente rode `make` se tiver o Make instalado).*

Para executar:
```bash
# No Windows (PowerShell / CMD):
.\lfa.exe

# No Linux / Git Bash:
./lfa
```

---

## 🌿 Fluxo no Git para o Grupo

1. **Clonar o repositório:**
   ```bash
   git clone https://github.com/HeitorHenriqueZ/Trabalho-LFA.git
   cd Trabalho-LFA
   ```
2. **Criar a sua branch antes de começar a programar:**
   * Integrante 1: `git checkout -b feat/parte1-io-export`
   * Integrante 2: `git checkout -b feat/parte2-lambda-teste`
   * Integrante 3: `git checkout -b feat/parte3-afd-min`
   * Integrante 4: `git checkout -b feat/parte4-operacoes`
3. **Programar apenas no seu arquivo `src/parteX_....c`**, compilar e testar pelo menu.
4. **Subir as alterações:**
   ```bash
   git add src/parteX_....c
   git commit -m "Implementa Parte X"
   git push -u origin nome-da-sua-branch
   ```
5. Abrir um **Pull Request** no GitHub para juntar na `main`.
