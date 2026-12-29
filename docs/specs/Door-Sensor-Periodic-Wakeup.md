# Seleção das fontes de despertar dos sensores H2 a bateria

**ID:** `EKOM-DOOR-PERIODIC-WAKEUP-001`

**Classe da fonte:** Normativa

**Versão:** 0.2

**Estado normativo:** `Active`

**Estado da implementação:** Implementada, com builds concluídos e homologação física pendente.

**Estado do workflow:** Concluída [`Done`] por decisão do Arquiteto em 29/12/2026

**Responsável arquitetural:** Marcelo Miranda

## Objetivo e alcance

Todo produto sensor em `client_154` que entra em deep sleep deve ter pelo
menos uma fonte de despertar habilitada e válida. A v0.2 estende a v0.1 de
porta para os produtos de presença e luminosidade. A regra também se aplica
às próximas composições de sensores que ofereçam deep sleep.

A configuração pertence a `App Client → Firmware features`; a composição
do produto seleciona as fontes e o board continua sendo a autoridade sobre
a pinagem e os recursos físicos. O recorte abrange Kconfig, guardas da
composição, firmwares de sensores e a exposição da pinagem já declarada pelo
board. Mudanças na API ou no contrato genérico da fachada, adição de pinos
ou recursos físicos, novos boards, coordenador, ISSP e protocolo ficam fora
do recorte.

## Relações normativas

- `Supersedes` a v0.1 deste documento, preservando configurações válidas
  já produzidas.
- `Amends` [Client Deep Sleep v0.11](Client-Deep-Sleep.md), seções 5, 7 e 8,
  quanto à composição conjunta obrigatória de timer e contato na porta
  (DEEPSLEEP-AC-011, DEEPSLEEP-DEC-012 e DEEPSLEEP-DEC-016). O contrato
  genérico da fachada, inclusive o diagnóstico para consumidores fora
  deste recorte, permanece aplicável.
- `Amends` [Client SDK Configurable Features v0.1](Client-SDK-Configurable-Features.md),
  seções 4, 5.1 e 7, quanto aos controles de deep sleep e à seleção de suas
  fontes. A validação de intervalo positivo permanece para timer ativo.
- `Amends` [Presence Sensor Battery H2 v0.2](Presence-Sensor-Battery-H2.md),
  seções 6.2, 8 e 10, quanto às fontes de despertar em PRESENCE-005,
  PRESENCE-006 e PRESENCE-AC-004.
  As exigências de preparo e rearme EXT1 se aplicam quando o GPIO está ativo.
- Preserva [Light Sensor Battery H2 v0.4](Light-Sensor-Battery-H2.md), seção
  3, quanto à obrigatoriedade do timer e à cadência de medição por boot.
- Aplica o [Repository Engineering Contract v0.1 Approved](../rfc/REPOSITORY-ENGINEERING-CONTRACT.md)
  e a [política de build e execução](Repository-Test-Execution-Policy.md).

## Requisitos

- **DPW-01 — Fontes selecionáveis.** O controle
  `IOTSMARTLINK154_ENABLE_PERIODIC_WAKEUP` seleciona a fonte por timer nos
  sensores em deep sleep que oferecem outra fonte. O intervalo em minutos só
  fica disponível com o timer ativo. O controle de despertar por GPIO é
  oferecido somente com deep sleep ativo e se o produto e o board oferecerem
  essa fonte. Porta e presença podem usar timer, GPIO ou ambos. Na
  luminosidade H2, cujo board oferece apenas a medição analógica, o timer é
  obrigatório e seu intervalo continua configurável.
- **DPW-02 — GPIO definido pelo board.** Com a fonte por GPIO disponível,
  o menu informa o pino padrão do board. A fonte usa a entrada física do
  sensor, inclusive sua configuração elétrica e seu vínculo com o report
  por evento. O Battery Digital Sensor H2 declara GPIO 14 para porta e
  presença e não possui alternativas. Outros pinos só podem ser selecionados
  se declarados pelo board como entradas de wakeup compatíveis com o sensor
  e elegíveis no target. A v0.2 não cria alternativas nem um campo numérico
  livre. Desativar o wakeup por GPIO não desativa a entrada nem a capability.
- **DPW-03 — Validação das combinações.** A tabela abaixo rege as fontes
  efetivas. O menu impede uma combinação sem fonte, exigindo o GPIO onde
  houver suporte ou mantendo o timer obrigatório onde ele for a única
  fonte. Uma configuração efetiva inválida que chegue à composição,
  inclusive GPIO solicitado e inválido, deve ser rejeitada antes de gerar
  um firmware utilizável, com diagnóstico que identifique a condição.
  Um intervalo residual não habilita o timer. Se o preparo de qualquer
  fonte solicitada falhar, o dispositivo permanece acordado conforme o
  contrato vigente de preparo. Reset e ciclo de alimentação não contam
  como fontes para esta regra.
- **DPW-04 — Defaults e compatibilidade.** Sem os novos ajustes, porta e
  presença conservam ambas as fontes ligadas e intervalos padrão de 15 e
  180 minutos. Luz conserva o timer de 15 minutos. Configurações da v0.1
  com timer da porta desabilitado continuam válidas, com GPIO ativo pelo
  board. Valores explícitos válidos do intervalo são preservados quando o
  timer estiver habilitado e zero permanece inválido como intervalo ativo.
  Porta e presença operam sem política de sleep quando o deep sleep for
  desabilitado. Em cada modo permanecem os comportamentos já contratados
  de boot, janela acordada, LED e reports das capabilities habilitadas.

| Timer | GPIO habilitado e válido | Fontes a armar |
|---|---|---|
| Sim | Não solicitado | Timer |
| Sim | Sim | Timer e GPIO |
| Não | Sim | GPIO |
| Não | Não | Combinação inválida |
| Qualquer | Solicitado, porém inválido | Combinação inválida |

## Critérios de aceite

| Critério | Cenário e resultado esperado | Evidência |
|---|---|---|
| DPW-AC-01 (DPW-01, DPW-04) | Construir porta e presença com defaults e luz no modo padrão. Resolver ambas as fontes na porta e presença, apenas timer na luz, e intervalos de 15, 180 e 15 minutos. Intervalo válido explícito é mantido; zero é rejeitado como intervalo ativo. | Kconfig resolvido, inspeção e builds H2. |
| DPW-AC-02 (DPW-01, DPW-02, DPW-04) | Desligar o timer na porta e presença. O intervalo some e o GPIO 14 fica exigido. A configuração anterior da porta sem timer continua funcionando. Em bancada autorizada, com entrada estável por mais de um intervalo anterior, observar ausência de wakeup periódico e despertar com report nas duas transições em ciclos distintos. | Kconfig, builds H2 e homologação física autorizada. |
| DPW-AC-03 (DPW-01, DPW-02) | Desligar o wakeup por GPIO na porta e presença e manter timer ativo. Somente o timer é armado, e a entrada do sensor continua composta para leitura e reports. O menu informa o pino do board sem oferecer outro GPIO. | Inspeção de menu, composição e builds H2. |
| DPW-AC-04 (DPW-03) | Tentar excluir a última fonte no menu. A configuração resultante sempre mantém uma fonte. Na luz, não há controle de GPIO nem modo sem timer. Uma combinação efetiva inválida injetada na fronteira da composição falha com diagnóstico antes de produzir firmware. | Kconfig e guardas da composição, com verificações negativas de configuração/build. |
| DPW-AC-05 (DPW-04) | Desabilitar deep sleep em porta e presença. Controles de wakeup ficam indisponíveis e o firmware opera sem política de sleep. | Kconfig, composição e builds H2. |

Os builds ESP32-H2 usam configurações isoladas. Nenhum artefato de teste
integra o recorte. Verificações negativas acima são de configuração e build.
Flash, monitor e homologação física dependem de autorização própria.

## Encerramento

Em 29/12/2026, o Arquiteto determinou o encerramento da v0.2 e sua promoção
para `main`. O relatório de implementação registra nove builds ESP32-H2
concluídos e as verificações negativas de configuração. A evidência física
de DPW-AC-02 permanece pendente e não é registrada como aprovada.
