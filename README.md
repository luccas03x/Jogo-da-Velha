<h1 align="center">Jogo da Velha com ESP32</h1>
<p align="center"><i>Jogo da velha com tela sensível ao toque, feito em C para o ESP32, com modo de dois jogadores e uma IA que não perde</i></p>

<p align="center">
  <img src="img/web.png" alt="Versão web do jogo da velha: o menu com a escolha entre X e O e uma partida vencida pelo X" width="100%">
</p>

<p align="center">
  <a href="https://luccas03x.github.io/Jogo-da-Velha-ESP32/"><b>🔗 Jogar no navegador</b></a>
</p>

---

## 📌 Sobre o projeto

O **Jogo da Velha com ESP32** foi feito como **projeto de A3** na **Universidade São Judas Tadeu**, em **2025**. Ele roda na placa **ESP32-2432S028R**, conhecida como *Cheap Yellow Display*, que já vem com uma tela colorida de 2,8 polegadas sensível ao toque.

O jogo tem:

- **Jogador vs Jogador**, com os dois na mesma tela
- **Jogador vs IA**, contra um adversário que nunca perde
- **Escolha do símbolo**: dá para jogar com X ou com O
- **Placar** e indicação de quem é a vez
- **Aviso de vitória ou empate**, e a próxima rodada começa sozinha

<p align="center">
  <img src="img/esp32.png" alt="Telas do jogo no ESP32: o menu, uma partida e o aviso de vitória do X" width="100%">
  <br>
  <sub>As telas do ESP32, geradas no computador a partir do código do projeto</sub>
</p>

## 🧠 Como a IA joga

A IA usa o algoritmo **minimax**. Antes de cada jogada, ela simula todas as continuações possíveis da partida e dá uma nota para o final de cada uma:

| Resultado | Nota |
|---|---|
| A IA vence | `+10` |
| Empate | `0` |
| O jogador vence | `-10` |

Na vez dela, a IA escolhe a maior nota. Na vez do jogador, ela supõe que ele vai fazer a melhor jogada possível. Por isso, o melhor resultado que dá para conseguir contra ela é o empate.

## 🛠️ Tecnologias

**Jogo no ESP32**

- C e C++ com o framework Arduino
- PlatformIO
- LVGL 9.5 (interface gráfica)
- TFT_eSPI (tela)
- XPT2046_Touchscreen (toque)

**Versão web**

- HTML5, CSS3 e JavaScript puro, sem frameworks
- GitHub Pages para publicar

## 🌐 Versão web

O jogo original precisa da placa para funcionar. Para dar para jogar sem ela, a pasta [`docs/`](docs/) tem uma **versão web**, com os mesmos modos, as mesmas regras e a mesma IA, passada de C para JavaScript. O visual foi refeito para o navegador e funciona no celular e no computador, em tema claro e escuro.

É só abrir o [link do jogo](https://luccas03x.github.io/Jogo-da-Velha-ESP32/). Para rodar localmente, basta abrir o `docs/index.html` no navegador.

## ▶️ Como executar

Você vai precisar da placa **ESP32-2432S028R**, de um cabo USB e do [VS Code](https://code.visualstudio.com/) com a extensão [PlatformIO](https://platformio.org/platformio-ide).

**1. Clone o repositório** e abra a pasta no VS Code. O PlatformIO baixa as bibliotecas sozinho.

```bash
git clone https://github.com/luccas03x/Jogo-da-Velha-ESP32.git
```

**2. Configure a tela.** No arquivo `User_Setup.h` da TFT_eSPI, coloque o driver e os pinos da placa.

**3. Configure a LVGL.** Copie o `lv_conf_template.h` da biblioteca com o nome `lv_conf.h`, troque o `#if 0` do começo por `#if 1` e ative estas opções:

```c
#define LV_USE_TFT_ESPI       1
#define LV_USE_PRIVATE_API    1
#define LV_FONT_MONTSERRAT_16 1
#define LV_FONT_MONTSERRAT_28 1
#define LV_FONT_MONTSERRAT_32 1
```

**4. Grave na placa** pelo botão *Upload* do PlatformIO ou pelo terminal:

```bash
pio run --target upload
```

> Os arquivos `User_Setup.h` e `lv_conf.h` ficam junto das bibliotecas, na pasta `.pio/`, que não vai para o GitHub. Por isso, os passos 2 e 3 precisam ser feitos em cada computador.

## 📁 Organização das pastas

| Pasta ou arquivo | O que tem |
|---|---|
| `src/main.cpp` | Inicialização da tela, do toque e da LVGL |
| `src/game_logic.c` | Verificação de vitória e a IA (minimax) |
| `src/ui/` | Menu, tela do jogo e caixa de mensagem |
| `src/styles/` | Cores, fontes e tamanhos da interface |
| `include/` | Arquivos de cabeçalho (`.h`) |
| `docs/` | Versão web publicada no GitHub Pages |
| `img/` | Imagens do README |
| `platformio.ini` | Placa e bibliotecas do projeto |

## 🔧 O que mudou na revisão

Em 2026 o projeto foi revisado com a ajuda do **Claude**, que ajudou a encontrar e corrigir um bug e a fazer a versão web.

- **Falha ao voltar para o menu.** O timer da IA era apagado ao sair da partida, mas o ponteiro `ai_timer` continuava guardando o endereço antigo. Depois de jogar contra a IA e, em seguida, no modo de dois jogadores, o mesmo timer era apagado duas vezes, o que podia travar o jogo. Agora o ponteiro volta para `NULL` assim que o timer é apagado.
- **Versão web.** O jogo ganhou uma versão para o navegador, para dar para jogar sem a placa.
