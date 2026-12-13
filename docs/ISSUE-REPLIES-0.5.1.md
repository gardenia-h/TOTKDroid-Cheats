# Respostas das issues para a 0.5.1-beta — postadas em 30/11 nas 18 issues

Release: https://github.com/mamcjr/TOTKDroid/releases/tag/v0.5.1-beta

Nenhuma resposta diz que um bug de Mali foi corrigido: só o POCO (Adreno) testou. Nenhuma issue é fechada aqui; as três
primeiras podem ser fechadas quando quem reportou confirmar.

---

## #62 (inglês)

This should be fixed in [0.5.1-beta](https://github.com/mamcjr/TOTKDroid/releases/tag/v0.5.1-beta). The icon layout only appeared while the minimap was on screen; now the hearts count too. I tested it by simulating a missing minimap, not with the Pro HUD itself. Could you tell me if the icon layout now shows up for you, and whether you have the Pro HUD on?

## #67 (inglês)

[0.5.1-beta](https://github.com/mamcjr/TOTKDroid/releases/tag/v0.5.1-beta) fixes this in my tests. The game draws a fused weapon's icon only once, and that draw was skipped while its shader was still being built. It now waits. With empty caches it was blank in 2 of 2 runs without the fix and drawn in 2 of 2 with it (POCO F7 Ultra). An icon that already came out blank may need the game restarted, or the weapon fused again. Could you check on your phone?

## #76 (inglês)

The missing icons, the other half of your report, should be fixed in [0.5.1-beta](https://github.com/mamcjr/TOTKDroid/releases/tag/v0.5.1-beta): the icon's only draw was skipped while its shader was being built, and it now waits. I tested fused weapon icons. If any item icon is still missing, please tell me which one, with a screenshot.

## #78 (inglês)

The black weapon icons in your inventory should be fixed in [0.5.1-beta](https://github.com/mamcjr/TOTKDroid/releases/tag/v0.5.1-beta) (same cause as #67). There is nothing specific for the load in that heavy area, so I'll keep this open for that.

---

## #101 (inglês e chinês)

[0.5.1-beta](https://github.com/mamcjr/TOTKDroid/releases/tag/v0.5.1-beta) has changes that may help here, but I couldn't reproduce the problem, so I can't say it's fixed. What you wrote ("wait a moment and it turns green") fits something I found: on Mali the GPU's results were often thrown away, or arrived after the game was told they were ready. Both are fixed. Please try Ultrahand with **Driver variables** empty and tell me if it grabs right away. If it doesn't, two things would help:

1. The log of that session (**Save a log file** on).
2. The same spot with **Video > Sync lag** off: does it change anything?

[0.5.1-beta](https://github.com/mamcjr/TOTKDroid/releases/tag/v0.5.1-beta) 有一些可能有帮助的改动，但我没能重现这个问题，所以不能说已经修好。你说的"等一下就会变绿"符合我发现的一个问题：在 Mali 上，GPU 的结果经常被丢弃，或者在游戏被告知完成之后才到达。这两点都已修改。请清空 **驱动程序变量**（Driver variables）后试试究极手，看是否马上能抓。如果还不行，请提供：1. 那次游戏的日志（打开 **保存日志文件**）；2. 在同一地点关闭 **Video > Sync lag** 后是否有变化。

## #97 (inglês)

Thanks for the two logs. Nothing in them points at Ultrahand directly, but they show your phone in copy mode, where I found two problems that could explain a target that stays on the old object: GPU results were thrown away, or arrived after the game was told they were ready. [0.5.1-beta](https://github.com/mamcjr/TOTKDroid/releases/tag/v0.5.1-beta) changes both. I couldn't reproduce your problem, so I need your test: does it still keep the same object when you aim elsewhere, and does **Video > Sync lag** off change it?

## #93 (inglês)

Thanks for the A/B runs. In copy mode, the list of memory regions the shaders use was too small, and a shader read zeros until a region came back. That can turn lighting dark or black, so it may be the cause of your black ground and squares; I haven't confirmed it. [0.5.1-beta](https://github.com/mamcjr/TOTKDroid/releases/tag/v0.5.1-beta) doubles that list. Please try it with **Driver variables** empty and *Draw-target reads in place* on **Automatic**, in the Depths and in a shrine, and tell me if either changed.

## #90 (inglês)

Sorry about the saves that crash on load. Your three logs show two GPU hangs (one at 07:33, one about 40 s after starting the Mali test build). I don't know the cause yet. [0.5.1-beta](https://github.com/mamcjr/TOTKDroid/releases/tag/v0.5.1-beta) limits shader loops that could run forever, which is one possible cause, and if the GPU still hangs, the log now lists the operations it didn't finish. Please load the Rito Village save with **Driver variables** empty and **Save a log file** on, and attach the log either way.

## #88 (inglês e chinês)

Thanks for both runs. Your log ends at 5-7 fps with no crash message, so it doesn't say why it closed. [0.5.1-beta](https://github.com/mamcjr/TOTKDroid/releases/tag/v0.5.1-beta) fixes a race in the imported memory mode your phone uses, where the game could read old GPU results. I don't know if that is the cause. Please play 40+ minutes with `LARECOMP_NO_DYNAMIC_RENDERING=0` only, as in your best run, and attach **both** totkrecomp-log.txt and totkrecomp-log-previous.txt after it closes.

感谢两次测试。你的日志停在 5-7 帧，没有崩溃信息，所以看不出为什么闪退。[0.5.1-beta](https://github.com/mamcjr/TOTKDroid/releases/tag/v0.5.1-beta) 修复了你手机所用的内存导入模式中的一个竞争问题（游戏可能读到旧的 GPU 结果），但我不确定这就是原因。请像最好的那次一样只填 `LARECOMP_NO_DYNAMIC_RENDERING=0`，玩 40 分钟以上，闪退后同时附上 totkrecomp-log.txt 和 totkrecomp-log-previous.txt。

## #96 (inglês)

Thanks. Your last message shows Android closed the game because the phone ran out of memory ("low memory", about 5.2 GB in use). The log before it shows frame rates up to 60 fps, with about 1.2 GB of RAM free. 0.5.1-beta has nothing for that. Please try **Frame rate** 30 and a lower internal resolution, close other apps, and tell me if it lasts longer.

## #119 e #123 (português)

Obrigado pelos testes e pelos logs. Os dois mostram a GPU parando de responder por vários segundos, e no fim o driver cancela o trabalho e o jogo fecha (são os "ms acumulados" que você vê). Ainda não sei a causa. A [0.5.1-beta](https://github.com/mamcjr/TOTKDroid/releases/tag/v0.5.1-beta) limita loops de shader que poderiam não terminar, uma causa possível, e dobra uma lista de memória que se atropelava no seu aparelho. Se travar de novo, o log agora mostra o que a GPU não terminou: anexe ele, por favor.

Sobre a Ultrahand não selecionar o alvo: há mudanças que podem ajudar, mas não consegui reproduzir aqui. Diga se melhorou, e se **Vídeo > Sync lag** desligado muda algo.

## #121 e #122 (português)

Obrigado pelos logs longos. Eles mostraram um problema real: no modo de cópias, a lista de regiões de memória que os shaders usam tinha 16 vagas, e nas suas sessões 142 e 151 regiões disputaram essas vagas, com mais de 1.000 recargas em cada uma. A [0.5.1-beta](https://github.com/mamcjr/TOTKDroid/releases/tag/v0.5.1-beta) tem 32 vagas e guarda as usadas mais recentemente; pela ordem dos seus logs, as recargas cairiam para cerca de 200-240. Não sei quanto disso vira fps. Pode repetir o santuário e a Ultrahand na 0.5.1 e mandar o log?

## #45 (português)

A [0.5.1-beta](https://github.com/mamcjr/TOTKDroid/releases/tag/v0.5.1-beta) muda coisas do modo de cópias que o seu Mali-G615 usa: a lista de memória dos shaders é maior, e os resultados da GPU não são mais descartados em bloco. Podem reduzir os glitches, mas não testei num aparelho Mali. Teste primeiro com as **Variáveis do driver** vazias e depois com `LARECOMP_RT_NARROW=0`, e diga em qual os glitches são menores.

## #125 (inglês)

Thanks for the 50 minute run. One thing from your log: the list of memory regions the shaders use was too small. 206 regions competed for 16 slots, with 1,261 reloads. [0.5.1-beta](https://github.com/mamcjr/TOTKDroid/releases/tag/v0.5.1-beta) has 32 slots. I don't know if that explains the fps falling after 30 minutes; heat could do it too. Please repeat the same session on 0.5.1 and attach the log.

If it crashes after a shrine or with Ultrahand, please attach totkrecomp-log-previous.txt right after.

## #126 (inglês)

Thanks for the log. The game crashed in its own code after 46 minutes, using a memory address that isn't valid. I can't tell yet what overwrote it. Your session is also the one with the most reloads of the shaders' memory list (2,189 for 165 regions). [0.5.1-beta](https://github.com/mamcjr/TOTKDroid/releases/tag/v0.5.1-beta) changes how GPU results reach the game's memory and enlarges that list. Either could matter, and neither is confirmed. Your log also lists a mod (*TOTK Optimizer*, 1 file): please try once without it, and attach the log if it crashes again.

## #124 (chinês e inglês)

感谢反馈。[0.5.1-beta](https://github.com/mamcjr/TOTKDroid/releases/tag/v0.5.1-beta) 没有专门针对画面模糊的改动。请告诉我手机型号，以及 **Video** 里的内部分辨率、放大方式和输出分辨率，并附一张截图和 .txt 格式的日志（不要 zip）。存档进不去的问题，如果再次出现，请附上当时的日志。

Thanks. 0.5.1-beta has nothing specific for the blurry picture. Please tell me your phone model and the internal resolution, upscaler and output resolution you use, with a screenshot and the log as .txt (not a zip). If the save fails to load again, please attach that log.

---

## Sem rascunho

- **#118:** pede para baixar um APK de origem desconhecida; não responder com link nem abrir o arquivo.
- **#120:** só tem um log, que não baixei.
- **#94:** nada novo desde a nossa última resposta.
- As issues antigas de fps baixo: a 0.5.1 não traz nada específico para elas.
