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

## Estrutura

```
*.cpp / *.h      Engine: Game (loop e states), Sprite, Text, Sound, Music,
                 Resources (cache de assets), InputManager, Camera, Geometry
Hexsum/          Código do jogo: states (menu, seleção, arena, vitória),
                 unidades, grade hexagonal, UI
img/             Imagens: units/<unidade>/<cor>/, arenas/<arena>/, ui/,
                 select/, tower/, effects/
sounds/ music/   Efeitos sonoros e músicas
font/            Fontes
SDL3*.dll        DLLs do SDL3 (64 bits), necessárias para rodar
```

## Convenções de código

- Código, comentários e nomes de assets em inglês.
- Tipos e métodos em `PascalCase`, variáveis e membros em `camelCase`,
  constantes e valores de enum em `UPPER_SNAKE_CASE`.
- Assets em `snake_case` minúsculo.
- `nullptr`, getters `const`, `override` nas classes derivadas e ownership
  explícito (`std::unique_ptr`, ou um comentário dizendo quem é o dono).
- Erros vão para `SDL_Log`; nada de `cout` de debug.

## Requisitos (Windows)

- **MinGW-w64 com GCC** (64 bits). Testado com o GCC 16.2 do [WinLibs](https://winlibs.com/) (UCRT, posix-seh), extraído em `C:\mingw64`.
- **SDL3 para MinGW**: os pacotes `*-devel-*-mingw` dos releases oficiais, com a pasta `x86_64-w64-mingw32` de cada um mesclada em `C:\SDL3`:
  - [SDL3](https://github.com/libsdl-org/SDL/releases) 3.4.22
  - [SDL3_image](https://github.com/libsdl-org/SDL_image/releases) 3.4.10
  - [SDL3_mixer](https://github.com/libsdl-org/SDL_mixer/releases) 3.2.6
  - [SDL3_ttf](https://github.com/libsdl-org/SDL_ttf/releases) 3.2.2

Se instalar em outras pastas, passe os caminhos para o make: `mingw32-make MINGW_DIR=D:/gcc SDL_DIR=D:/libs/SDL3`.

## Compilar e rodar

Com `C:\mingw64\bin` no PATH:

```sh
mingw32-make        # compila (objetos em build/, gera HexSum.exe na raiz)
mingw32-make run    # compila e roda
mingw32-make clean  # apaga build/ e o exe
```

O jogo precisa rodar a partir da raiz do repositório, para encontrar `img/`, `font/`, `music/`, `sounds/` e as DLLs.

### VS Code

O repositório traz a configuração em `.vscode/` (extensões C/C++ e Makefile Tools):

- **Ctrl+Shift+B** compila.
- **F5** compila e abre o jogo no depurador (gdb).
- O IntelliSense já aponta para `C:\SDL3\include` e para o GCC em `C:\mingw64`.
