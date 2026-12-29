# Despertar periódico opcional no sensor de porta H2 a bateria

**ID:** `EKOM-DOOR-PERIODIC-WAKEUP-001`

**Classe da fonte:** Normativa

**Versão:** 0.1

**Estado normativo:** `Draft`

**Estado da implementação:** Implementada, com builds concluídos e homologação física pendente.

**Estado do workflow:** Em andamento [`In Progress`]

**Responsável arquitetural:** Marcelo Miranda

## Objetivo e alcance

Permitir que o sensor de porta H2 a bateria entre em deep sleep e
desperte pelo contato da porta sem o despertar periódico. A opção pertence
à composição desse produto, em qualquer board compatível que forneça o
contato de wakeup conforme o contrato vigente.

O recorte abrange o Kconfig e a composição do produto em `client_154/main`.
Preserva os contratos da fachada de deep sleep, do board, da telemetria de
bateria, dos relatórios por evento e do protocolo ISSP. Os demais produtos,
o coordenador e os componentes compartilhados ficam fora do recorte.

## Relações normativas

- `Amends` [Client Deep Sleep v0.11](Client-Deep-Sleep.md), seções 5, 7 e 8,
  quanto à composição conjunta das fontes (DEEPSLEEP-AC-011,
  DEEPSLEEP-DEC-012 e DEEPSLEEP-DEC-016). A regra de timer de 15 minutos
  aplica-se ao default com timer habilitado. A seção 4 permanece aplicável.
- `Amends` [Client SDK Configurable Features v0.1](Client-SDK-Configurable-Features.md),
  seções 4, 5.1 e 7, quanto à visibilidade do intervalo e à seleção do timer
  para o sensor de porta. CLIENTCFG-005 e CLIENTCFG-006 continuam aplicáveis
  quando o intervalo estiver ativo. Os demais contratos de energia e bateria
  permanecem aplicáveis.
- Aplica o [Repository Engineering Contract v0.1 Approved](../rfc/REPOSITORY-ENGINEERING-CONTRACT.md)
  e a [política de build e execução](Repository-Test-Execution-Policy.md).

## Requisitos

- **DPW-01** — O SDK Configuration Editor oferece o booleano
  `IOTSMARTLINK154_ENABLE_PERIODIC_WAKEUP` em `Firmware features` somente
  para o sensor de porta H2 a bateria com deep sleep habilitado. O default é
  habilitado, inclusive para configurações anteriores sem o símbolo.
- **DPW-02** — Com o timer habilitado na porta, o intervalo em minutos
  continua disponível, com default de 15, suporte aos valores válidos já
  configurados e as validações vigentes. Com o timer desabilitado na porta,
  o campo fica indisponível e um valor residual não arma a fonte. Zero
  permanece inválido como intervalo ativo.
- **DPW-03** — Com deep sleep habilitado e timer desabilitado, a porta
  entra em deep sleep sob as condições vigentes, arma o contato como única
  fonte configurada e reporta a transição após despertar pelo contato.
  O sinal de vida produzido pelos despertares periódicos deixa de ocorrer
  nesse modo. A falha de preparo do contato continua impedindo o sleep.
- **DPW-04** — A porta com deep sleep desabilitado continua em operação sem
  política de sleep. Presença e luz mantêm suas opções, defaults e fontes
  atuais. A opção nova não é oferecida para os demais produtos.

## Critérios de aceite e evidências

| Critério | Cenário, ação e resultado esperado | Evidência |
|---|---|---|
| DPW-AC-01 (DPW-01, DPW-02) | Configurar porta com deep sleep a partir de configuração sem o booleano. O timer fica habilitado, usa 15 min com defaults e preserva intervalo válido explícito. O zero segue rejeitado. | Inspeção da configuração resolvida, do delta e build H2. |
| DPW-AC-02 (DPW-02, DPW-03) | Desmarcar o timer com deep sleep ativo e intervalo anterior de 1 min. O campo fica indisponível e só o contato é armado. Com a porta estável, observar o dispositivo dormir por mais de 1 min, com margem para o timer da bancada. Abrir e fechar em ciclos de sleep distintos deve despertar o dispositivo e reportar o novo estado. | Configuração resolvida, build H2 e homologação física autorizada. |
| DPW-AC-03 (DPW-04) | Desabilitar deep sleep na porta e selecionar separadamente presença e luz. A opção nova fica indisponível nos três cenários. A porta segue sem política de sleep e presença e luz preservam seus timers. | Inspeção da configuração e da composição, com builds H2 nessas configurações. |

A implementação inclui builds canônicos isolados das configurações da tabela.
Nenhum artefato de teste integra o recorte. Flash, monitor e homologação em
bancada dependem de autorização própria. Build e inspeção não comprovam
despertar físico.
