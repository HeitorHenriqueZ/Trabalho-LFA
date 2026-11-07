# Trabalho Prático de LFA — Manipulação e Operações em Autômatos Finitos

> **Data de entrega:** 19/11  
> **Linguagem:** C puro (**+2 pontos extras**)  
> **Equipe:** 4 integrantes

---

## 📌 Situação atual

| Parte | Itens | Situação |
| :--- | :--- | :--- |
| **Parte 1** — entrada e exportação | Leitura do arquivo + item 10 | ✅ Pronta |
| **Parte 2** — lambda e palavras | Itens 1, 2 e 5 | ✅ Pronta |
| **Parte 3** — AFD e minimização | Itens 3 e 4 | ✅ Pronta |
| **Parte 4** — operações | Itens 6, 7, 8 e 9 | ⏳ A fazer |

O detalhe de cada item, os testes com resultado esperado e os pontos de atenção estão no [`TODO.md`](TODO.md).

---

## 📋 As 10 funcionalidades pedidas

Conforme passado em aula (fotos na pasta [`docs/`](docs/)):

1. **Converter AFN com múltiplos estados iniciais para AFN-λ**
2. **Converter AFN-λ para AFN** *(remove as transições vazias usando o fecho-λ)*
3. **Converter AFN para AFD** *(construção de subconjuntos)*
4. **Minimizar AFD** *(remove estados inalcançáveis e junta estados equivalentes)*
5. **Testar palavras** — **5A** pelo terminal e **5B** por arquivo `.txt`
6. **União** de 2 AFDs *(automato 1 ∪ automato 2)*
7. **Interseção** de 2 AFDs *(automato 1 ∩ automato 2)*
8. **Subtração** de 2 AFDs *(automato 1 − automato 2)*
9. **Complemento** de 1 AFD *(complemento do automato 1)*
10. **Exportar AFs** *(salva o autômato no mesmo formato do arquivo de entrada)*

<p align="center">
  <img src="docs/requisitos_quadro.jpeg" width="45%" alt="Requisitos do quadro" />
  <img src="docs/formato_entrada_quadro.jpeg" width="45%" alt="Formato de entrada do quadro" />
</p>

---

## 🛠️ Como compilar e rodar

Você só precisa do `gcc`. Na pasta do projeto:

```bash
gcc -Wall -Wextra -std=c99 -Iinclude src/*.c -o lfa
```

*(Ou rode `make`, se tiver o Make instalado.)* A compilação não deve mostrar nenhum warning.

Para executar:

```bash
# Windows (PowerShell / CMD):
.\lfa.exe

# Linux / Git Bash:
./lfa
```

> ⚠️ Use o **gcc** (no Windows, o MinGW). A lista de arquivos do menu usa `dirent.h`, que não existe no compilador do Visual Studio (MSVC).

---

## 🖥️ Como usar o programa

### Automato 1 e automato 2

O programa guarda **até 2 autômatos** ao mesmo tempo, como pede o formato do quadro:

- **automato 1** é o principal e obrigatório. As opções que trabalham com um só autômato (1, 2, 3, 4, 5, 9 e 10) usam ele.
- **automato 2** é opcional e só serve como **segundo operando** da união (6), interseção (7) e subtração (8).

Na subtração, a ordem importa: o programa sempre calcula **automato 1 − automato 2**.

### O menu

| Opções | O que fazem |
| :--- | :--- |
| `[1]` a `[4]` | Conversões e minimização. **O resultado substitui o automato 1**, então dá para encadear: `[2]` → `[3]` → `[4]`. |
| `[5]` | Testa palavras no **último resultado**. Antes, mostra qual autômato será usado e de onde ele veio. Depois pergunta o modo: `[1]` terminal, `[2]` arquivo ou `[0]` voltar ao menu. |
| `[6]` a `[9]` | Operações entre AFDs. O resultado vira o último resultado, mas **não** substitui o automato 1. |
| `[10]` | Exporta o último resultado para um arquivo. |
| `[11]` | Carrega um arquivo de autômato. |
| `[12]` a `[16]` | Carregam **exemplos prontos**, embutidos no código, para testar cada parte sem precisar de arquivo. |
| `[17]` | Mostra o automato 1 e o automato 2 atuais. |

Detalhes que ajudam no uso:

- **Escolha de arquivos pela lista:** nas opções `[11]` e `[5]` → `[2]`, o programa lista os arquivos disponíveis e você escolhe pelo número. A opção `[0]` permite digitar outro caminho.
  - `[11]` lista os arquivos de autômato em `exemplos/`, `docs/` e na pasta do projeto, onde ficam os arquivos exportados.
  - `[5]` lista os arquivos de palavras em `exemplos/palavras/` e na pasta do projeto.
- **Histórico:** o título do `[5]` mostra a origem do autômato e as operações já aplicadas. Exemplo: `AUTOMATO ATUAL - exemplos/exemplo_quadro.txt > [2] AFN-Lambda p/ AFN`.
- **Tela limpa:** a tela é limpa depois de cada opção escolhida no menu.
- **Sair do teste pelo terminal:** digite `sair`.
- **Respostas inválidas:** na pergunta do modo do `[5]`, uma letra ou um número fora das opções faz o programa perguntar de novo. Nas listas de arquivos, um número inválido volta ao menu. No menu principal, digite só números: uma letra fecha o programa.

### Exemplo de uso

1. `[11]` → escolha `exemplos/exemplo_quadro.txt` (carrega o autômato).
2. `[2]` (converte para AFN sem λ).
3. `[5]` → `[2]` → escolha `exemplos/palavras/palavras_quadro.txt` (testa as palavras).
4. `[10]` → digite `resultado.txt` (exporta o resultado).

---

## 📄 Formatos de arquivo

### Arquivo de autômato (opção 11)

É o formato do quadro ([foto](docs/formato_entrada_quadro.jpeg) e [transcrição](docs/formato_entrada_quadro.txt)):

```text
{
  "automato 1": {
    "alfabeto": {"a", "b"},
    "estados": {"Q0", "Q1", "Q2"},
    "estados-finais": {"Q2"},
    "estados-iniciais": {"Q0"},
    "transicoes": [
      ["Q0", "Q0", "a"],
      ["Q1", "Q2", "&"]
    ]
  },
  "automato 2": { ... }
}
```

- Cada transição é `["origem", "destino", "simbolo"]`.
- **`&` é a transição vazia (λ).** Por decisão de projeto, `L`, `l` e `lambda` também valem como λ.
- O `"automato 2"` é opcional.
- As chaves podem vir em qualquer ordem.

O arquivo do professor pode ter pequenas diferenças de escrita, então a leitura é tolerante:
- `"automato1"`, `"Autômato 1"`, `"estados finais"` e `"estados_finais"` são aceitos;
- listas com `{ }` ou `[ ]` são aceitas;
- `:` faltando e vírgula sobrando são tolerados;
- nomes sem aspas são aceitos.

O arquivo [`exemplo_variacoes_formato.txt`](exemplos/exemplo_variacoes_formato.txt) junta essas variações.

Se algo estiver errado no arquivo (por exemplo, um estado usado sem ter sido declarado), o programa mostra um `[AVISO]` com o número da linha. Se o arquivo não puder ser lido, os autômatos que já estavam carregados continuam como estavam.

### Arquivo de palavras (opção 5 → 2)

Uma palavra por linha. Use `&` para a palavra vazia. Linhas em branco são ignoradas.

```text
a
ab
&
```

---

## 👥 Divisão do trabalho

O projeto foi dividido em **4 arquivos `.c` independentes**, um por integrante, todos baseados no mesmo cabeçalho [`include/automato.h`](include/automato.h). Assim, cada um programa no seu arquivo sem gerar conflito de merge e sem esperar o colega.

| Parte | Arquivo | Funcionalidades | Como testar sem depender dos outros |
| :--- | :--- | :--- | :--- |
| **Parte 1** ✅ | [`parte1_io_teste.c`](src/parte1_io_teste.c) | Leitura do arquivo de entrada<br>**Item 10:** exportar | `[11]` → escolher um exemplo → `[17]`<br>Exportar: `[13]` → `[10]` → `[11]` no arquivo exportado → tem que ficar igual |
| **Parte 2** ✅ | [`parte2_afn_lambda.c`](src/parte2_afn_lambda.c) | **Item 1:** múltiplos iniciais → AFN-λ<br>**Item 2:** fecho-λ e AFN-λ → AFN<br>**Item 5:** testar palavras | Item 1: `[14]` → `[1]`<br>Item 2: `[13]` → `[2]`<br>Item 5: `[13]` → `[5]` → `[2]` → `palavras_quadro.txt` |
| **Parte 3** ✅ | [`parte3_afd_min.c`](src/parte3_afd_min.c) | **Item 3:** AFN → AFD<br>**Item 4:** minimizar AFD | Item 3: `[15]` (AFN sem λ) → `[3]`<br>Item 4: `[16]` (AFD não mínimo) → `[4]` |
| **Parte 4** ⏳ | [`parte4_operacoes.c`](src/parte4_operacoes.c) | **Itens 6, 7 e 8:** união, interseção e subtração<br>**Item 9:** complemento | `[12]` (2 AFDs prontos) → `[6]`, `[7]`, `[8]` e `[9]` |

> 💡 **Resultado esperado de cada teste:** está no [`TODO.md`](TODO.md), no bloco `COMO TESTAR SOZINHO` dentro de cada função que falta fazer e nos comentários de cada `carregar_exemplo_...` em [`src/automato_utils.c`](src/automato_utils.c).

> 💡 **Teste que vale para todas as partes:** uma conversão (itens 1 a 4) **nunca** muda as palavras aceitas. Teste as mesmas palavras com `[5]` antes e depois de converter: o resultado tem que ser igual.

> ⚠️ **Regra de ouro:** cada integrante edita **apenas o seu arquivo `src/parteX_....c`**. Mudanças em `automato.h`, `automato_utils.c` ou `main.c`, que são usados por todos, devem ser combinadas com o grupo antes.

> ⚠️ **Memória (pilha):** cada `Automato` ocupa cerca de 138 KB. **Não declare vários `Automato` locais** numa mesma função; use `static Automato x;` dentro da função. As dicas em cada função mostram onde.

---

## 🗂️ Estrutura de pastas

```text
Trabalho-LFA/
 ├── include/
 │    └── automato.h               # Struct Automato + protótipos das 10 funcionalidades
 ├── src/
 │    ├── main.c                   # Menu interativo (opções 1 a 17)
 │    ├── automato_utils.c         # Funções auxiliares prontas, usadas por todas as partes
 │    ├── parte1_io_teste.c        # Parte 1: leitura do arquivo e exportação (10)
 │    ├── parte2_afn_lambda.c      # Parte 2: múltiplos iniciais (1), AFN-λ -> AFN (2) e testar palavras (5)
 │    ├── parte3_afd_min.c         # Parte 3: AFN -> AFD (3) e minimizar AFD (4)
 │    └── parte4_operacoes.c       # Parte 4: união (6), interseção (7), subtração (8) e complemento (9)
 ├── exemplos/
 │    ├── exemplo_quadro.txt             # Exemplo exato passado pelo professor no quadro
 │    ├── exemplo_multiplos_iniciais.txt # AFN com 2 estados iniciais (Parte 2)
 │    ├── exemplo_2_afds.txt             # Dois AFDs prontos (Parte 4)
 │    ├── exemplo_variacoes_formato.txt  # Variações de escrita do formato (testa a tolerância da leitura)
 │    ├── exemplo_ciclo_lambda.txt       # Ciclo de transições λ (Q0→Q1→Q2→Q0): o fecho-λ não pode travar
 │    └── palavras/                      # Listas de palavras para a opção 5
 │         ├── palavras_quadro.txt              # Para exemplo_quadro.txt / opção [13]
 │         ├── palavras_quadro_formatacao.txt   # Mesmo autômato, com linha em branco, espaços e CRLF
 │         ├── palavras_multiplos_iniciais.txt  # Para exemplo_multiplos_iniciais.txt / opção [14]
 │         └── palavras_2_afds.txt              # Para exemplo_2_afds.txt / opção [12]
 ├── docs/                         # Fotos do quadro e transcrições
 ├── TODO.md                       # Status, testes e pontos de atenção
 └── Makefile
```

---

## 🧠 A `struct Automato` e as funções auxiliares

Em [`include/automato.h`](include/automato.h), todo autômato é representado assim:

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

Limites: **64 estados** (`MAX_ESTADOS`), **32 símbolos** (`MAX_SIMBOLOS`) e nomes de até **63 caracteres** (`MAX_NOME`).

Funções prontas para todas as partes:

**Em [`src/automato_utils.c`](src/automato_utils.c):**
- `inicializar_automato(&af)` — zera um autômato novo.
- `adicionar_estado(&af, "Q0")` — adiciona o estado (se ainda não existir) e retorna o índice dele. **Retorna `-1` se passar de 64 estados:** sempre verifique.
- `buscar_estado(&af, "Q0")` — retorna o índice do estado, ou `-1` se ele não existir.
- `adicionar_simbolo(&af, "a")` e `buscar_simbolo(&af, "a")` — o mesmo, para o alfabeto.
- `adicionar_transicao(&af, "Q0", "Q1", "a")` — cria uma transição normal, ou uma transição λ se o símbolo for `"&"`.
- `contar_estados_iniciais(&af)` e `obter_unico_estado_inicial(&af)` — quantos iniciais existem e o índice do primeiro.
- `eh_afd(&af)` — retorna 1 se o autômato já é um AFD (1 inicial, sem λ e no máximo 1 destino por símbolo).
- `tornar_afd_total(&afd)` — completa o AFD com um estado de erro `"Q_ERRO"` quando falta alguma transição (usado na Parte 4). Veja os pontos de atenção no [`TODO.md`](TODO.md).
- `unificar_alfabetos(&af1, &af2)` — deixa os dois autômatos com os mesmos símbolos nos mesmos índices, antes do produto cartesiano da Parte 4.
- `imprimir_automato_terminal(&af, "TITULO")` — mostra o autômato no terminal.

**Da Parte 2 ([`src/parte2_afn_lambda.c`](src/parte2_afn_lambda.c)):**
- `calcular_fecho_lambda(&af, estado, fecho)` — preenche o fecho-λ de um estado.
- `testar_palavra(&af, "ab")` — retorna 1 se a palavra é aceita. Útil para conferir os resultados da Parte 4.

Nas funções que ainda faltam (Parte 4), há um **passo a passo comentado (`TODO`)** com a lógica de cada uma.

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
