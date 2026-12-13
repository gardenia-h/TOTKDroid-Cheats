**Beta 0.5.2.** A **câmera por toque** agora gira pela distância que o dedo percorre, como nos jogos de tiro de celular.

> **Nenhum arquivo do jogo vem junto.** Você precisa do seu próprio dump de *Tears of the Kingdom* com a atualização **1.4.3** aplicada (`exefs` e `romfs`, ou o `romfs` como um único `romfs.bin`).

Atualiza por cima das versões anteriores sem apagar os saves. **Não desinstale o app antes**: isso apaga os saves.

## O que mudou

- **Câmera direta no toque:** antes, o arrasto virava analógico. Um arrasto rápido batia no teto do analógico e o resto se perdia, e a vertical passava por dois filtros do jogo. Agora o arrasto vira graus direto na câmera do jogo. Vale para o layout de ação e para o arrasto do layout clássico; nos dois o modo já vem ligado. Controles e giroscópio não mudam.

  Medido no POCO F7 Ultra, em graus por 100 pixels, na mesma build com a câmera antiga e a nova:

  | | Antiga | Nova |
  |---|---|---|
  | Arrasto lento / médio / rápido, 30 fps | 4,1 / 5,9 / 1,5 | 11,2 / 11,1 / 11,1 |
  | Arrasto lento / médio / rápido, 60 fps | 4,2 / 6,5 / 1,7 | 11,2 / 11,1 / 11,1 |
  | Vertical, 30 / 60 fps | 0,7 / 0,9 | 8,3 / 8,3 |
  | Mira do arco, lento / rápido | 13 / 1,7 (30 fps) | 5,3 a 5,8 / 5,2 (60 fps) |

- **Ajustes > Controles:** "Câmera direta" (desligada, volta ao comportamento antigo), "Sensibilidade da câmera", "Sensibilidade vertical da câmera" e "Sensibilidade da mira (arco, arremesso)", nos 12 idiomas do menu. 100% gira 160 graus por altura de tela.
- **Ultramão:** o objeto segurado segue o arrasto, e sacudir o dedo solta a peça. Testado com um avião da Autoconstrução.

**Não testado:** trava de alvo, veículo, cavalo, luneta, câmera da Purah Pad, Recall, escudo-surfe, arremesso e cenas; andar e girar com dois dedos de verdade (os testes foram com arrastos injetados); outros celulares. A Autoconstrução ainda usa o analógico. Depois de arrastar, a câmera mantém a inclinação em que você a deixou. Se algo ficar estranho, desligue "Câmera direta" e conte o que aconteceu.

A câmera é adaptada do [totk-pc-recomp](https://github.com/valentderah/totk-pc-recomp) (MIT), com taxas da Weeping of the Empire (MIT). Créditos em `NOTICE.md`; as medidas em `docs/CAMERA-TOQUE-2026-11-30.md`.

**Seguem abertos:** as issues do 0.5.1 em Mali e em Dimensity (#126, #127, #128, #129) não mudam nesta versão.

**Licença:** com a geração de quadros, este APK é distribuído sob a **GPL-3.0-or-later** (a pasta `runtime/nvn/vulkan/lsfg/` vem do Swap2-Native/Eden). O resto do código continua MIT. Veja `NOTICE.md`.

> Como o LAS Recomp, este projeto é feito quase todo com IA (Claude, da Anthropic, pelo Claude Code), dirigido, testado e revisado por uma pessoa.

---

**Beta 0.5.2.** The **touch camera** now turns by how far the finger goes, as in phone shooters.

> **No game files are included.** You need your own dump of *Tears of the Kingdom* with update **1.4.3** applied (`exefs` and `romfs`, or the `romfs` as a single `romfs.bin`).

Installs over earlier versions and keeps your saves. **Don't uninstall the app first**: that deletes the saves.

## What changed

- **Direct touch camera:** a drag used to become a stick. A fast drag hit the stick's ceiling and the rest was lost, and the vertical went through two of the game's filters. Now the drag turns into degrees straight in the game's camera. It covers the action layout and the classic layout's drag, and it is on by default in both. Controllers and gyro don't change.

  Measured on the POCO F7 Ultra, in degrees per 100 pixels, in the same build with the old and the new camera:

  | | Old | New |
  |---|---|---|
  | Slow / medium / fast drag, 30 fps | 4.1 / 5.9 / 1.5 | 11.2 / 11.1 / 11.1 |
  | Slow / medium / fast drag, 60 fps | 4.2 / 6.5 / 1.7 | 11.2 / 11.1 / 11.1 |
  | Vertical, 30 / 60 fps | 0.7 / 0.9 | 8.3 / 8.3 |
  | Bow aim, slow / fast | 13 / 1.7 (30 fps) | 5.3 to 5.8 / 5.2 (60 fps) |

- **Settings > Controls:** "Direct camera" (off, it goes back to the old behaviour), "Camera sensitivity", "Vertical camera sensitivity" and "Aim sensitivity (bow, throw)", in the menu's 12 languages. 100% turns 160 degrees per screen height.
- **Ultrahand:** the held object follows the drag, and shaking the finger detaches the piece. Tested with an Autobuild plane.

**Not tested:** lock-on, vehicles, horses, the scope, the Purah Pad camera, Recall, shield surfing, throwing and cutscenes; walking and turning with two real fingers (the tests used injected drags); other phones. Autobuild still uses the stick. After a drag the camera keeps the tilt you left it at. If something feels off, turn "Direct camera" off and tell us what happened.

The camera is adapted from [totk-pc-recomp](https://github.com/valentderah/totk-pc-recomp) (MIT), with rates from Weeping of the Empire (MIT). Credits in `NOTICE.md`; the measurements in `docs/CAMERA-TOQUE-2026-11-30.md`.

**Still open:** the 0.5.1 issues on Mali and Dimensity (#126, #127, #128, #129) don't change in this version.

**License:** with frame generation, this APK is distributed under the **GPL-3.0-or-later** (the `runtime/nvn/vulkan/lsfg/` folder comes from Swap2-Native/Eden). The rest of the code stays MIT. See `NOTICE.md`.

> Like LAS Recomp, this project is made almost entirely with AI (Claude, by Anthropic, through Claude Code), directed, tested and reviewed by a person.
