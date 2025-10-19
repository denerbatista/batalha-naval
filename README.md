# 🛳️ Jogo de Batalha Naval (C)

Implementação em **C** conforme o PDF *Jogo de Batalha Naval*: uso de **vetores e matrizes** para representar o tabuleiro, com três níveis (Novato, Aventureiro e Mestre).

## ✅ O que está implementado

- **Nível Novato**
  - Tabuleiro `10x10` zerado (água = `0`).
  - Dois navios de tamanho `3`: um **horizontal** e um **vertical** (`3` no tabuleiro).
  - Validação simples de **limites** e **não sobreposição**.
  - Impressão do tabuleiro no console.

- **Nível Aventureiro**
  - Tabuleiro `10x10`.
  - Quatro navios de tamanho `3`: dois **HV** (horizontal/vertical) e **dois diagonais** (principal `↘` e secundária `↙`).
  - Validação simples de limites e sobreposição.
  - Impressão do tabuleiro no console.

- **Nível Mestre**
  - Mantém tabuleiro `10x10` com navios.
  - **Habilidades especiais** como matrizes `5x5` (0/1):
    - **Cone** (aponta para baixo, abre da linha do topo em direção à base).
    - **Cruz** (linha e coluna centrais).
    - **Octaedro** (losango por distância de Manhattan).
  - **Sobreposição** das habilidades no tabuleiro centradas em coordenadas escolhidas, marcando `5` onde a habilidade atinge (sem sobrescrever navios).
  - Impressão do tabuleiro com **Água (0)**, **Navio (3)** e **Área de Habilidade (5)**.

> Observação: As coordenadas dos navios e das habilidades estão **fixas no código**, como o PDF orienta (sem entrada do usuário).

---

## 🗂️ Estrutura

```
batalha-naval-c/
├─ main.c         # Código-fonte completo (3 níveis)
├─ README.md
├─ .gitignore
└─ LICENSE
```

---

## 🧪 Compilar e executar

```bash
gcc main.c -o batalha
./batalha
```

Você verá três quadros impressos, um por nível, com a legenda:
- `0` = Água
- `3` = Navio
- `5` = Área de habilidade

---

## 🧭 Onde alterar posições

Abra `main.c` e ajuste, se desejar:

```c
/* Nível Novato */
place_ship_hv(board, 2, 2, 3, 1);  // H
place_ship_hv(board, 5, 6, 3, 0);  // V

/* Nível Aventureiro */
place_ship_hv(board, 1, 1, 3, 1);
place_ship_hv(board, 7, 0, 3, 1);
place_ship_diag_main(board, 3, 3, 3);
place_ship_diag_anti(board, 0, 9, 3);

/* Nível Mestre - origens das habilidades 5x5 */
int origin_cone_row = 1, origin_cone_col = 2;
int origin_cross_row = 5, origin_cross_col = 5;
int origin_oct_row   = 8, origin_oct_col   = 7;
```

---

## 🚀 Subir no GitHub (passo a passo)

```bash
git init
git add .
git commit -m "feat: batalha naval (C) — novato, aventureiro e mestre"
git branch -M main
git remote add origin https://github.com/<seu-usuario>/<seu-repo>.git
git push -u origin main
```

---

## 📄 Licença

MIT — veja `LICENSE`.
