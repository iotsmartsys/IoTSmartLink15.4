# EKOM — Mapa da Fonte Única da Verdade

**Classe da fonte:** Normativa

**Estado da fonte:** Vigente

**Escopo:** Todo o repositório IoTSmartLink15.4

O mapa localiza autoridade, estrutura e relações sem duplicar contratos
detalhados. O índice responde onde está a fonte; a árvore, como o domínio se
organiza; o diagrama, como os alvos separados se conectam.

## 1. Governança

| Área | Fonte | Tipo | Estado |
|---|---|---|---|
| Instruções para agentes | `AGENTS.md` | Normativo | Active; EKOM 5.0 |
| Método e perfis | `/Users/marcelocostamiranda/source/EKM-guidelines` | Normativo externo | EKOM 5.0 vigente |
| Contrato de engenharia | `docs/rfc/REPOSITORY-ENGINEERING-CONTRACT.md` | Normativa | v0.1 Approved; Marcelo Miranda, 07/09/2026 |
| Qualificação do repositório | `docs/rfc/REPOSITORY-READINESS.md` | Operacional | Conditionally Ready; alcance inicial habilitado; raiz e automações excluídos |
| Reavaliação do alcance tipado | `docs/reports/repository-readiness/2026-09-08T160535Z-v0.1-dbc2eeac-typed-values.md` | Evidência | Alcance inicial preservado, sem nova habilitação |
| Avaliação de qualificação | `docs/reports/repository-readiness/2026-09-08T010746Z-v0.1-92b3d036.md` | Evidência | Onze áreas confrontadas; RR-01 resolvido por aprovação humana; alcance inicial Ready |
| Diretriz local | `docs/rfc/EKOM-GUIDELINES.md` | Normativo local | Active |
| Mapa | `docs/rfc/KNOWLEDGE-MAP.md` | Normativo | Active |
| Histórico EKOM | `docs/rfc/EKOM-CHANGELOG.md` | Operacional | Active |
| Dossiê do sistema | `docs/specs/SYSTEM-DOSSIER.md` | Informativo | Active |
| Decisões arquiteturais | `docs/adr/` | Normativo | ADR-0001 a ADR-0006 Accepted; ADR-0006 registra decisões confirmadas de valores tipados, sem implementação; ADR-0005 com evento 6 implementado e encerramento humano da luminosidade; ADR-0001 com nota de reavaliação de 14/08/2026 |
| Relatórios | `docs/reports/` | Evidência histórica | Roteamento EKOM 5.0 vigente |
| Débitos técnicos | Seção 7 deste mapa | Normativo | `EKOM-DEBT-0001` a `EKOM-DEBT-0005` Quitados [`Remediated`] |
| Registros EKM 1.x | `docs/history/ekom-1x/` | Histórico | Superseded para novas atuações |

Os arquivos `CLAUDE.md` e `.github/copilot-instructions.md` são adaptadores e
não criam autoridade paralela.

## 2. Índice de domínios e autoridade

| Domínio | Fonte normativa | Estado do workflow | Código principal | Evidência | Cobertura |
|---|---|---|---|---|---|
| Arquitetura ISSP | `docs/specs/ISSP-Architecture.md`; ADR-0001 | Concluída | `components/issp_*` | Builds e hardware históricos | Revisado |
| Commissioning | `docs/specs/ISSP-Commissioning.md` | Concluída | Network manager, transporte e coordenador | Hardware histórico | Revisado |
| Componentes reutilizáveis | `docs/specs/ISSP-Reusable-Components.md`; ADR-0001 | Concluída | `components/issp_*` | Dois consumidores locais | Revisado |
| Bootstrap `SmartSysApp` | `docs/specs/ISSP-Configurable-Bootstrap.md`; ADR-0001 | Concluída para v1.5 | `components/issp_app_154` | Build H2 e hardware históricos; suítes não executadas | Revisado |
| Variantes de firmware | `docs/specs/Firmware-Variants-Menuconfig.md`; ADR-0002 | Concluída | `client_154/main/` | Builds e hardware aprovados; suítes não executadas | Revisado |
| Deep sleep do client | `docs/specs/Client-Deep-Sleep.md`; `docs/specs/ISSP-Configurable-Bootstrap.md`; `docs/specs/ISSP-Reusable-Components.md`; `docs/specs/Firmware-Variants-Menuconfig.md`; ADR-0002 | v0.10 e v0.11 em implementação [`In Progress`] | `components/issp_app_154`; `issp_core`; `issp_behaviors`; `issp_transport_154`; `client_154/main/` | Análises das v0.3 a v0.11 e relatórios de implementação da v0.10 e da v0.11; build canônico H2 da v0.11 executado; suítes não executadas | v0.11 implementada em código; DEEPSLEEP-AC-012 pendente de hardware |
| Fontes de despertar dos sensores H2 a bateria | [Door-Sensor-Periodic-Wakeup.md](../specs/Door-Sensor-Periodic-Wakeup.md) | v0.2 Concluída [`Done`] por decisão do Arquiteto | Kconfig, composição dos sensores e board em `client_154/main/` | [Análise e implementação](../reports/door-sensor-periodic-wakeup/) | Ao menos uma fonte por sensor em deep sleep; homologação física pendente |
| Identidade de reports | `docs/specs/ISSP-Report-Identity.md`; ADR-0004 | v0.3 Concluída [`Done`] | `components/issp_core`; `issp_transport_154`; `components/issp_app_154`; `coordinator_154/main/report_data_policy.c` | Análise, implementação e revisão v0.3; builds concluídos; comportamento funcional relatado validado em hardware | Implementada e validada; ressalvas diagnósticas, normativas e cenários adversos aceitos como risco residual |
| Registry do coordenador | `docs/specs/ISSP-Coordinator-Paired-Device-Registry.md` | Implementação; validação pendente | `coordinator_154/main/device_registry*` | Build C6; 24 casos não executados | Especificado |
| Targets e testes | `docs/specs/Repository-Test-Execution-Policy.md`; ADR-0003 | Concluída | guards CMake e test apps | 63 casos preservados e não executados; builds H2/C6 | Revisado |
| Consolidação ISSP | `docs/specs/ISSP-Consolidation.md` | Concluída | Client e coordenador | Auditoria e hardware históricos | Revisado |
| Protocolo wire ISSP | `docs/specs/ISSP-Typed-Values.md`; `docs/specs/ISSP-Report-Identity.md`; `EKM-GAP-0002` | v3 implementado nos dois codecs; revisão pendente; protocolo integral ainda aberto | `issp_protocol.cpp`; `iot154_packet.h` | Vetores dourados host-native em ambos os targets | Cobertura parcial |
| Enlace ACK/retry | `docs/specs/ISSP-Report-Identity.md`; `EKM-GAP-0006` | Identidade v2 concluída; correlação exige `report_id` | Transporte, executor e coordenador | Análises, implementações e revisões v0.2/v0.3; comportamento funcional relatado validado em hardware | Implementado e validado no caminho funcional; cenários adversos da fronteira UART aceitos sem execução própria |
| Nível de bateria do client | `docs/specs/Client-Battery-Level.md` (`EKOM-BATTERY-001`); ADR-0005 | v0.5 Concluída [`Done`]; análise **Pronta** [`Ready`]; ADR-0005 `Accepted` | `components/issp_app_154`; `components/issp_behaviors`; `client_154/main/` | Análise, implementação e revisão v0.5; builds H2 concluídos; testes em hardware executados e aceitos pelo Arquiteto | Implementada, revisada e validada em hardware; riscos residuais preservados e débitos relacionados posteriormente quitados |
| Features configuráveis do client | `docs/specs/Client-SDK-Configurable-Features.md` (`EKOM-CLIENT-CONFIG-001`); ADR-0002 | v0.1 Concluída [`Done`] por decisão do Arquiteto | `client_154/main/`; lifecycle periódico da bateria | Análise `Ready`; implementação recuperada da execução `32091116616`; hierarquia `App Client` validada pelo Arquiteto; builds H2 default, sem deep sleep, sem bateria e alternativo concluídos | Implementada e aceita pelo Arquiteto; testes, flash, monitor e hardware `Not Executed` |
| Sensor de luminosidade a bateria | `docs/specs/Light-Sensor-Battery-H2.md` (`EKOM-LIGHT-001`) | v0.4 Done; validada em hardware e encerrada pelo Arquiteto | Produto/board Light Sensor H2; CMake/Kconfig; capability existente de bateria | Análise v0.4: `docs/reports/light-sensor-battery-h2/analysis/2026-09-08T203902Z-v0.4-2cd00a8a-implementability-analysis.md` | v0.3 Done preservada; v0.4 implementada: `docs/reports/light-sensor-battery-h2/implementation/2026-09-09T015214Z-v0.4-9eba30c9-implementation.md`; sete builds H2; validação humana: `docs/reports/light-sensor-battery-h2/validation/2026-09-09T022704Z-v0.4-a89aef87-human-validation.md` |
| Sensor de presença a bateria | `docs/specs/Presence-Sensor-Battery-H2.md` (`EKOM-PRESENCE-001`); ADR-0005 | v0.2 Concluída [`Done`] por decisão do Arquiteto em 07/09/2026 | `client_154/main/`; `components/issp_app_154`; `components/issp_behaviors`; tradução de eventos do coordenador | Análise v0.1: `docs/reports/presence-sensor-battery-h2/analysis/2026-09-07T194045Z-v0.1-373a6d1b-implementability-analysis.md`; `Not Ready — Specification Defect` histórico; análise v0.2 `Ready`: `docs/reports/presence-sensor-battery-h2/analysis/2026-09-07T195422Z-v0.2-a5290532-implementability-analysis.md`; B1 descartado na nova versão | Implementação: `docs/reports/presence-sensor-battery-h2/implementation/2026-09-07T201126Z-v0.2-d2e5d43e-implementation.md`; builds H2/C6 e exemplo concluídos; hardware não executado |
| Identidade de capability | ADR-0005 `Accepted`; `EKOM-DEBT-0001`; `EKOM-DEBT-0004` | Modelo e tipo 4 implementados; remediação v0.2 Concluída [`Done`] | `components/issp_app_154`; `client_154/main/firmwares`; `examples/issp_minimal_client`; `coordinator_154/main` | Análise `Ready`; implementações e revisões; builds H2/C6; validações em hardware aceitas pelo Arquiteto | Implementada e validada; débitos relacionados quitados |
| Remediação de débitos técnicos | `docs/specs/Technical-Debt-Remediation.md` (`EKOM-DEBT-REMEDIATION-001`); ADR-0005 | v0.2 Concluída [`Done`] por decisão do Arquiteto | `components/issp_app_154`; `client_154/main`; `examples/issp_minimal_client`; `coordinator_154/main`; `client_154/sdkconfig` | Análise `Ready`; implementações e revisões; builds H2/C6; validações em hardware declaradas suficientes pelo Arquiteto | Implementação validada; `EKOM-DEBT-0001` a `EKOM-DEBT-0005` quitados |
| Protótipo da raiz | `EKM-GAP-0007` | Não mapeado | `main/`; `sdkconfig` | Nenhuma evidência normativa | Inventariado |
| Valores tipados ISSP | `docs/specs/ISSP-Typed-Values.md` v0.1; ADR-0006 | v0.1 In Progress; implementação entregue para Revisão | Core, transporte, coordenador e consumidores locais | `docs/reports/issp-typed-values/analysis/2026-09-08T160535Z-v0.1-dbc2eeac-implementability-analysis.md` | Preparação v3 implementada; 13 builds concluídos; testes/hardware não executados; `docs/reports/issp-typed-values/implementation/2026-09-08T194643Z-v0.1-6f534630-implementation.md` |
| Percentuais fracionários | `docs/specs/Fractional-Percentage-Reports.md` v0.1; ADR-0006 | Draft; Not Ready — Architectural Prerequisite | Behaviors de luz/bateria e tradução C6 | `docs/reports/fractional-percentage-reports/analysis/2026-09-08T160535Z-v0.1-dbc2eeac-implementability-analysis.md` | Depende da preparação tipada implementada e validada |

## 3. Árvore de conhecimento

```text
IoTSmartLink15.4
├── Runtime targets
│   ├── client_154 — ESP32-H2
│   │   ├── Product firmware
│   │   │   ├── Single smart plug
│   │   │   ├── Door sensor battery H2 — door_sensor_battery_h2, com wake_led e digital_input_wakeup
│   │   │   ├── Light sensor battery H2 — percentual ADC por boot; bateria opcional v0.4 concluída; hardware validado pelo Arquiteto
│   │   │   └── Presence sensor battery H2 — presence_sensor_battery_h2, v0.2 concluída; hardware não executado
│   │   ├── Board model
│   │   │   ├── Current client ESP32-H2 wiring
│   │   │   ├── Light Sensor H2 — LDR GPIO2/10 kohm; recurso de bateria ADC1 canal 0 implementado na v0.4
│   │   │   └── Battery Digital Sensor H2 — battery_digital_sensor_h2, recursos digitais compartilhados por porta e presença
│   │   └── SmartSysApp + componentes ISSP compartilhados
│   │       ├── Deep sleep opt-in — timer e EXT1 por contato ou presença, configurados pelo produto
│   │       │   └── Porta e presença H2 a bateria — timer e entrada do board, ao menos um ativo
│   │       ├── Features via menu `App Client` — energia, bateria e GPIO de reset; v0.1 concluída
│   │       ├── Identidade de report gerada no client — v0.3 concluída
│   │       ├── Luminosidade relativa — LightSensorBehavior, endpoint 1 e evento 6
│   │       ├── Nível de bateria — v0.5 concluída; implementação e hardware aceitos
│   │       └── Estado da telemetria de bateria — endpoint 3, evento 4; implementação e hardware validados
│   └── coordinator_154 — ESP32-C6
│       ├── commissioning e rádio
│       ├── registry persistente
│       ├── commands, reports e ACKs
│       ├── janela volátil de deduplicação por report_id — v0.3 concluída
│       └── ponte JSON-lines/UART para o host — tradução do estado de bateria implementada e validada
├── Conexão lógica
│   ├── ISSP sobre IEEE 802.15.4 — v3 tipado em código, revisão pendente
│   └── Valores tipados v3 construídos → percentuais fracionários ainda dependentes de validação/reanálise
├── Evidência de integração
│   └── examples/issp_minimal_client
├── Conhecimento
│   ├── specs — contratos
│   ├── adr — decisões duráveis
│   ├── reports — execuções e evidências
│   └── rfc
│       ├── mapa, diretriz local e transações
│       ├── REPOSITORY-ENGINEERING-CONTRACT — v0.1 aprovada, regras de construção
│       └── REPOSITORY-READINESS — avaliação e habilitação por alcance
└── Protótipo não classificado
    └── projeto ESP-IDF da raiz
```

Product firmware define comportamento e capabilities; board model define
recursos e pinagem físicos; componentes compartilhados fornecem capacidades e
plataforma; client e coordenador não compartilham código de aplicação.

## 4. Diagrama de relações

```mermaid
flowchart LR
    TypedDraft["Valores tipados v3 · implementados · revisão pendente"] -.->|"dependência ainda sujeita a validação e reanálise"| FractionDraft["Draft: percentuais float · dependência arquitetural"]
    Host["Host"] -->|"commands · JSON-lines/UART"| Coordinator["coordinator_154<br/>ESP32-C6"]
    Coordinator -->|"events and results · JSON-lines/UART"| Host
    Coordinator -->|"discovery responses · commands · ACKs v3"| Client["client_154<br/>ESP32-H2"]
    Client -->|"discovery · reports com report_id · ACKs v3"| Coordinator
    Product["Product firmware"] --> Client
    Board["Board model"] --> Product
    DigitalBoard["Battery Digital Sensor H2"] -->|"digital_input + digital_input_wakeup"| BatteryProducts["Porta ou presença"]
    BatteryProducts --> Product
    SensorWakeSpec["Sensores H2 em deep sleep · ao menos uma fonte"] -.->|"timer ou GPIO do board"| BatteryProducts
    SensorWakeSpec -.->|"timer obrigatório"| LightProduct
    LightBoard["Light Sensor H2 · GPIO2"] -->|"light_measurement"| LightProduct["Luminosidade por boot · timer configurável"]
    LightBatterySpec["v0.4 · bateria opcional · Done · hardware validado"] -.->|"battery_measurement ADC1 canal 0"| LightBoard
    LightBatterySpec -.->|"nível endpoint 2 · estado endpoint 3"| LightProduct
    LightProduct --> Product
    Shared["SmartSysApp + ISSP components"] --> Client
    Contract["Contrato de engenharia<br/>v0.1 Approved"] --> Qualification["Repository Readiness<br/>Conditionally Ready"]
    Assessment["Avaliação + decisão humana<br/>alcance inicial habilitado"] --> Qualification
    Qualification -.->|"governa elegibilidade de implementação"| Client
    Qualification -.->|"governa elegibilidade de implementação"| Coordinator
```

As setas entre os alvos representam protocolo ISSP sobre IEEE 802.15.4, não
dependência de código entre seus diretórios.

## 5. Lacunas

| ID | Estado | Lacuna | Critério de encerramento | Dependência |
|---|---|---|---|---|
| `EKM-GAP-0001` | Closed | Arquitetura removida durante consolidação | Conteúdo restaurado e validado | ISSP Architecture v1.1 |
| `EKM-GAP-0002` | Partial | Layout wire v2 de reports especificado e implementado; contrato wire integral ainda não consolidado em fonte dedicada | Layout, tipos, checksum, endianness e compatibilidade de todo o protocolo validados e consolidados | `ISSP-Report-Identity.md` cobre somente o corte v2 necessário |
| `EKM-GAP-0003` | Open | Matriz estável requisito–evidência incompleta | Matriz vigente e verificável | Recorte próprio |
| `EKM-GAP-0004` | Closed | Contratos e prova de reutilização | Dois consumidores e compatibilidade comprovados | Componentes reutilizáveis |
| `EKM-GAP-0005` | Closed | Destino dos relatórios de validação indefinido | `docs/reports/` e roteamento EKOM 3.2 adotados | Reconciliação EKOM 3.2 concluída |
| `EKM-GAP-0006` | Partial | Identidade e ACK v2 funcionais no caminho principal relatado em hardware; fronteira UART adversa ainda sem evidência | Identidade e ACK v2 repetidos em hardware, com fronteira UART adversa observada | `ISSP-Report-Identity.md`; ADR-0004 |
| `EKM-GAP-0007` | Open | Projeto ESP-IDF da raiz não classificado | Propósito, target e autoridade definidos ou projeto retirado | Decisão arquitetural futura |

Uma lacuna registrada não autoriza preenchimento por suposição.

## 6. Manutenção

**Namespace de transações, lacunas e débitos:** `EKOM-CHG`, `EKOM-GAP` e
`EKOM-DEBT` vigentes | `EKM-CHG` e `EKM-GAP` legados

Débitos técnicos aceitos ficam na seção 7 e seguem a `ADR-0013` do EKOM externo.
Lacuna é conhecimento ausente; débito é correção conscientemente postergada.
Nenhum agente aceita débito, quitação ou substituição por autoridade própria.

Atualize este mapa quando autoridade, responsabilidade, relação material,
estado, evidência ou lacuna mudar. Reconcilie a árvore quando composição ou
responsabilidade mudar e o diagrama quando a conexão entre alvos mudar.

Somente o Arquiteto determina Concluída ou Reaberta. Não remova uma entrada sem
indicar o destino do conhecimento correspondente.

## 7. Débitos técnicos

Registro canônico dos débitos aceitos, conforme a `ADR-0013` do EKOM 4.4. A
aceitação registra a postergação consciente; **não** torna conforme o que está
em desconformidade nem altera evidência.

A remediação dos cinco débitos está especificada em
`docs/specs/Technical-Debt-Remediation.md` (`EKOM-DEBT-REMEDIATION-001`), v0.2
Concluída [`Done`]. Em 19/08/2026, depois de validar a implementação em
hardware, o Arquiteto declarou a especificação integralmente atendida e
determinou a quitação dos cinco registros. As condições e critérios originais
permanecem abaixo para preservar o histórico e a rastreabilidade.

| ID | Estado | Condição | Alcance |
|---|---|---|---|
| `EKOM-DEBT-0001` | Quitado [`Remediated`] | A configuração pública não expõe `eventType`, a fachada injeta o tipo e a unicidade é por endpoint | Fachada `SmartSysApp`; `single_smart_plug`; `door_sensor_battery_h2`; `examples/issp_minimal_client`; `smart_sys_app_test` |
| `EKOM-DEBT-0002` | Quitado [`Remediated`] | O bootstrap aponta para a ADR-0005 e para a especificação que estendem a semântica de endpoint e evento | `docs/specs/ISSP-Configurable-Bootstrap.md` |
| `EKOM-DEBT-0003` | Quitado [`Remediated`] | O build do coordenador confronta conjunto e associação semântica da tabela com a ADR-0005 | `coordinator_154/main/iot154_packet.h`; `coordinator_154/main/verify_event_registry.cmake` |
| `EKOM-DEBT-0004` | Quitado [`Remediated`] | O host distingue estado calibrado, aproximado e inerte pela capability de estado da telemetria | `EKOM-BATTERY-001`; coordenador; contrato host |
| `EKOM-DEBT-0005` | Quitado [`Remediated`] | O `client_154/sdkconfig` rastreado está alinhado aos defaults e à baseline da decisão A9 | `client_154/sdkconfig`; `docs/specs/Firmware-Variants-Menuconfig.md` |

### `EKOM-DEBT-0001` — identidade de capability nas capabilities existentes

- **Evidência original:** `SwitchConfig.eventType` e `DoorSensorConfig.eventType` em
  `components/issp_app_154/include/SmartSysApp.h`; `hasDuplicateEndpoint`
  compara o par em `components/issp_app_154/src/smart_sys_app.cpp`; consumidores
  em `client_154/main/firmwares/` e `examples/issp_minimal_client/main/main.cpp`.
- **Consequência:** um product firmware pode compor um sensor de porta
  declarando o tipo de evento de plug, e nada no sistema detecta; o host receberia
  rótulo incorreto. Duas capabilities podem ainda compartilhar endpoint com
  eventos distintos.
- **Postergação:** aceita pelo Arquiteto em 14/08/2026, tratando o retrofit como
  débito em vez de bloquear `EKOM-BATTERY-001`.
- **Critério de quitação:** `eventType` removido das configurações públicas das
  capabilities existentes; tipo injetado pela fachada; unicidade por endpoint
  vigente; firmwares e exemplo migrados; `smart_sys_app_test` reconciliado por
  especificação que o inclua explicitamente no recorte.
- **Quitação:** determinada pelo Arquiteto em 19/08/2026 após implementação da
  v0.2, builds canônicos e validações em hardware declaradas suficientes.
- **Gatilho de reavaliação:** introdução de um terceiro produto, de uma segunda
  instância da mesma capability num mesmo firmware, ou observação de rótulo
  incorreto no host.
- **Relações:** ADR-0005; `docs/specs/Client-Battery-Level.md`;
  `docs/specs/ISSP-Configurable-Bootstrap.md`;
  `docs/specs/Firmware-Variants-Menuconfig.md`;
  `docs/specs/ISSP-Reusable-Components.md`, cuja prova de dois consumidores
  depende do exemplo migrado.

### `EKOM-DEBT-0002` — relação normativa não navegável

- **Evidência original:** `ISSP-Configurable-Bootstrap.md` afirmava que `endpointId` e
  `eventType` permanecem configuráveis e com a semântica atual; a ADR-0005
  declara `Amends` sobre essa semântica, sem que a especificação aponte de volta.
- **Consequência:** quem ler apenas o bootstrap não descobre que sua semântica
  foi estendida, e pode compor produto por uma regra revogada.
- **Postergação:** aceita pelo Arquiteto em 14/08/2026.
- **Critério de quitação:** bootstrap emendado citando a ADR-0005 como origem da
  extensão.
- **Quitação:** determinada pelo Arquiteto em 19/08/2026; o bootstrap foi
  emendado e a v0.2 foi declarada integralmente atendida.
- **Gatilho de reavaliação:** aceitação da ADR-0005, ocorrida em 14/08/2026; o
  gatilho foi atendido pela remediação posteriormente autorizada.
- **Relações:** ADR-0005; `docs/specs/ISSP-Configurable-Bootstrap.md`.

### `EKOM-DEBT-0003` — tabela de tipos de evento sem guarda

- **Evidência original:** `IOT154_EVENT_DOOR`, `IOT154_EVENT_POWER` e
  `IOT154_EVENT_BATTERY_LEVEL_PERCENT` em `coordinator_154/main/iot154_packet.h`;
  tradução em `type_from_event` e `value_from_event`, com rótulo genérico
  `"Device"` para tipo não registrado.
- **Consequência:** a ADR-0005 é a única autoridade sobre a tabela, e nada
  impede que o cabeçalho divirja dela; um tipo não registrado passa despercebido
  como capability genérica no host.
- **Postergação:** aceita pelo Arquiteto em 14/08/2026.
- **Critério de quitação:** confronto verificável entre a tabela em código e o
  registro da ADR, por fonte normativa dedicada ou por guarda automática.
- **Quitação:** determinada pelo Arquiteto em 19/08/2026; a guarda de build
  confronta conjunto e associações e possui evidências positiva e negativa C6.
- **Gatilho de reavaliação:** alocação de um tipo de evento novo, ou
  encerramento de `EKM-GAP-0002`.
- **Relações:** ADR-0005; `EKM-GAP-0002`.

### `EKOM-DEBT-0004` — observabilidade da telemetria de bateria

- **Evidência original:** `BATTERY-016` e o segundo desvio arquitetural de
  `Client-Battery-Level.md` mantinham a capability inerte e observável apenas em
  log local; `BATTERY-015` mantinha o modo degradado sem sinalização ao host.
- **Consequência:** o host não distingue dispositivo sem bateria de dispositivo
  com medição defeituosa, nem percentual calibrado de percentual aproximado.
- **Postergação:** aceita pelo Arquiteto em 14/08/2026; os riscos residuais
  correspondentes foram declarados naquele encerramento e posteriormente
  remediados no recorte da v0.2.
- **Critério de quitação:** o host passa a distinguir ambas as condições por
  meio observável, sem valor sentinela que amplie o domínio do evento.
- **Quitação:** determinada pelo Arquiteto em 19/08/2026 após validação em
  hardware da implementação da capability de estado e de sua tradução.
- **Gatilho de reavaliação:** primeiro caso de campo em que a distinção for
  necessária, ou introdução de diagnóstico equivalente no coordenador.
- **Relações:** `docs/specs/Client-Battery-Level.md`; ADR-0005.

### `EKOM-DEBT-0005` — configuração rastreada divergente da baseline declarada

- **Evidência original:** `client_154/main/Kconfig.projbuild` mantinha `Single smart plug`
  e `Current client ESP32-H2 wiring` como defaults; a decisão A9 de
  `docs/specs/Firmware-Variants-Menuconfig.md` determina a mesma baseline; o
  `client_154/sdkconfig` rastreado seleciona `Door sensor battery H2` e `Door
  Sensor Battery H2`.
- **Consequência:** build que reutilize diretamente o `sdkconfig` rastreado não
  representa a composição default declarada, o que torna ambígua a baseline de
  entrega sem regeneração ou seleção explícita.
- **Postergação:** aceita pelo Arquiteto em 15/08/2026. O arquivo deve permanecer
  como está e sua correção não integra `EKOM-CLIENT-CONFIG-001`.
- **Critério de quitação:** alinhar conscientemente o `sdkconfig` rastreado à
  composição declarada como baseline e registrar a evidência correspondente,
  ou emendar a fonte normativa para declarar outra baseline.
- **Quitação:** determinada pelo Arquiteto em 19/08/2026; o `sdkconfig`
  rastreado foi alinhado à baseline declarada e os builds H2 foram concluídos.
- **Gatilho de reavaliação:** próxima alteração do `sdkconfig` rastreado, dos
  defaults do menu ou da composição usada como baseline de entrega.
- **Relações:** `docs/specs/Firmware-Variants-Menuconfig.md`;
  `docs/specs/Client-SDK-Configurable-Features.md`.
