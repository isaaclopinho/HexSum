# SDL Engine + HexSum

Uma engine 2D pequena em C++, feita originalmente com SDL2 e portada para SDL3, junto com **HexSum**, um jogo de estratégia por turnos em grade hexagonal feito com ela.

![Menu do HexSum](img/menu_background.png)

## O jogo

Dois jogadores se revezam comandando um rei e invocando unidades (soldado, arqueiro, clérigo) numa arena hexagonal com torres. Cada unidade tem pontos de ação para mover, atacar ou usar a habilidade especial.

| Controle | Ação |
|---|---|
| Qualquer tecla | Sair do menu inicial |
| Clique esquerdo | Selecionar unidade, escolher destino ou alvo, usar botões |
| `X` | Mover |
| `C` | Atacar |
| `V` | Habilidade especial (rei, arqueiro, clérigo) |
| `Z` | Passar a vez da unidade |
| `Esc` | Sair |
| `F11` | Tela cheia |
| `F3` | Overlay de debug (FPS, objetos, caixas) |

## Estrutura

```
engine/          A engine (a mesma da branch master): Game, State, GameObject,
                 Sprite, Text, Sound, Music, Resources, InputManager, Camera...
game/            O HexSum: states (menu, seleção, arena, vitória), unidades,
                 grade hexagonal, torres e HUD
img/             Imagens: units/<unidade>/<cor>/, arenas/<arena>/, ui/,
                 select/, tower/, effects/
sounds/ music/   Efeitos sonoros e músicas
font/            Fontes
```

A documentação da engine (classes, loop principal, como fazer um jogo novo) está no README da branch `master`.

## Convenções de código

- Código, comentários e nomes de assets em inglês.
- Tipos e métodos em `PascalCase`, variáveis e membros em `camelCase`,
  constantes e valores de enum em `UPPER_SNAKE_CASE`.
- Assets em `snake_case` minúsculo.
- `nullptr`, getters `const`, `override` nas classes derivadas e ownership
  explícito (`std::unique_ptr`, `CreateObject`, ou um comentário dizendo quem é o dono).
- Erros vão para `SDL_Log`; nada de `cout` de debug.

## Compilar e rodar

Precisa de CMake 3.26+, um compilador C++17 (GCC, Clang ou MSVC) e Git. Funciona no Windows, no Linux e no macOS.

```sh
cmake --preset debug               # configura (build/debug)
cmake --build --preset debug       # compila
cmake --build --preset debug --target run    # compila e roda
```

O executável e tudo de que ele precisa (DLLs do SDL, `img/`, `font/`, `music/`, `sounds/`) ficam em `build/debug/bin`, e ele pode ser aberto de qualquer pasta.

### SDL3

Se o CMake não encontrar o SDL3 instalado, ele baixa e compila o SDL3, o SDL3_image, o SDL3_ttf e o SDL3_mixer junto com o projeto. Isso leva alguns minutos, só na primeira vez.

Para usar um SDL3 já instalado, passe o caminho em `CMAKE_PREFIX_PATH`. No Windows com MinGW, os pacotes `*-devel-*-mingw` dos releases oficiais, com a pasta `x86_64-w64-mingw32` de cada um mesclada em `C:\SDL3`, já têm um preset pronto:

```sh
cmake --preset debug-local-sdl
cmake --build --preset debug-local-sdl
```

### VS Code

Com as extensões C/C++ e CMake Tools:

- **Ctrl+Shift+B** configura e compila (preset `debug-local-sdl`).
- **F5** compila e abre o jogo no depurador (gdb).
- O IntelliSense lê o `build/debug/compile_commands.json` gerado pelo CMake.
