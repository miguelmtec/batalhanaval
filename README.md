
# Batalha Naval — Tema 5 (Nível Mestre) ⚓

**Habilidades especiais e áreas de efeito**  
Este projeto adiciona três habilidades ao tabuleiro 10x10 usando **matrizes 5x5**: **Cone**, **Cruz** e **Octaedro (losango)**.

## ✅ Requisitos atendidos
- Matrizes de habilidade com `0` e `1`, **geradas dinamicamente** com condicionais
- Sobreposição das habilidades no **tabuleiro 10x10**
- **Limites checados** ao aplicar as habilidades
- Exibição clara: `0` água, `3` navio, `5` área de habilidade
- Código comentado, identado e com nomes descritivos

## 🔧 Compilação e Execução
GCC (Linux/macOS):
```bash
gcc batalha_naval.c -o batalha_naval
./batalha_naval
```

Windows (PowerShell/CMD):
```bat
gcc batalha_naval.c -o batalha_naval.exe
batalha_naval.exe
```

## 🧱 Estruturas principais
- `matriz_cone()` — abre a área a partir do topo (vértice) e expande por linha: `|col-centro| <= linha`
- `matriz_cruz()` — 1 quando `linha == centro || coluna == centro`
- `matriz_octaedro()` — 1 quando `|r-centro| + |c-centro| <= raio` (losango)
- `aplica_habilidade()` — centraliza a matriz no ponto de origem e marca `5` onde não houver navio (`3`)

## ✏️ Ajustes rápidos
- Tamanho da habilidade (ímpar): `#define H 5`
- Origens no tabuleiro:
```c
const int ORIGEM_CONE_L = 2, ORIGEM_CONE_C = 2;
const int ORIGEM_CRUZ_L = 5, ORIGEM_CRUZ_C = 5;
const int ORIGEM_OCTA_L = 7, ORIGEM_OCTA_C = 3;
```
- Posição dos navios: função `posiciona_navios()`

## 🖨️ Saída esperada (exemplo)
- O programa imprime o **tabuleiro inicial**, as **matrizes 5x5** geradas e o **tabuleiro final** com as áreas marcadas (`5`).

---

Sinta-se livre para mover as origens e mudar o tamanho `H` (mantenha ímpar) para testar diferentes áreas de efeito.
