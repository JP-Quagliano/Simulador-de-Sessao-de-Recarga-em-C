# Sprint 1 — Simulador de Sessão de Recarga em C

Projeto desenvolvido em linguagem C para simular uma sessão básica de recarga de veículo elétrico em um eletroposto comercial.

## Objetivo

O programa permite:

- Iniciar e finalizar uma sessão de recarga;
- Informar tipo de usuário;
- Informar horário de início;
- Informar tempo de recarga;
- Simular energia consumida;
- Aplicar regras simples de cobrança;
- Exibir relatório final da sessão.

## Regras utilizadas

O carregador possui potência fixa de **7.0 kW**.

A energia consumida é calculada assim:

```text
energia = potência × tempo
```

Como a simulação trabalha hora por hora, a cada hora de recarga são adicionados **7.0 kWh**.

## Tarifas

O sistema usa duas tarifas:

| Horário | Regra | Valor |
|---|---|---|
| 18h até 22h | Horário de pico | R$ 1,20 por kWh |
| Demais horários | Horário normal | R$ 0,90 por kWh |

Usuários com assinatura recebem **15% de desconto** sobre a tarifa aplicada.

## Estruturas usadas no código

### Condicionais

O programa utiliza `if / else` para:

- Validar dados digitados;
- Identificar horário de pico;
- Exibir o tipo de usuário no relatório.

Também utiliza `switch` para aplicar a regra de desconto de acordo com o tipo de usuário.

### Repetições

O programa utiliza:

- `do-while` para permitir simular mais de uma sessão;
- `do-while` na validação de entrada de dados;
- `while` para limpar entradas inválidas;
- `for` para simular a recarga hora por hora.

## Como compilar

No terminal, dentro da pasta do projeto, execute:

```bash
gcc main.c -o simulador_recarga
```

## Como executar

No Linux/macOS:

```bash
./simulador_recarga
```

No Windows, usando GCC/MinGW:

```bash
simulador_recarga.exe
```

Caso queira gerar o executável com extensão `.exe` no Windows:

```bash
gcc main.c -o simulador_recarga.exe
```

## Exemplo de execução

Entrada usada no exemplo:

```text
Tipo de usuário: 2
Hora de início: 19
Tempo de recarga: 3
Simular outra sessão: n
```

Saída esperada:

```text
========================================
     SIMULADOR DE SESSAO DE RECARGA
========================================
Sistema executado via terminal.
Potencia fixa do carregador: 7.0 kW
----------------------------------------
Tipo de usuario:
1 - Sem assinatura
2 - Com assinatura
Escolha uma opcao: 2
Hora de inicio da recarga (0 a 23): 19
Tempo de recarga em horas (1 a 24): 3

Iniciando sessao de recarga...
----------------------------------------
Hora | Energia (kWh) | Tarifa | Custo
----------------------------------------
19:00 |          7.00 | R$ 1.02 | R$ 7.14
20:00 |          7.00 | R$ 1.02 | R$ 7.14
21:00 |          7.00 | R$ 1.02 | R$ 7.14
----------------------------------------
Sessao finalizada.

========================================
       RELATORIO FINAL DA RECARGA
========================================
Tipo de usuario: Com assinatura
Desconto aplicado: 15% sobre a tarifa
Hora de inicio: 19:00
Hora de fim: 22:00
Tempo de recarga: 3 hora(s)
Potencia do carregador: 7.0 kW
Energia consumida: 21.00 kWh
Tarifa media aplicada: R$ 1.02 por kWh
Custo total da sessao: R$ 21.42
========================================

Deseja simular outra sessao? (s/n): n

Programa encerrado. Obrigado por utilizar o simulador.
```

## Organização do projeto

```text
Sprint1-Simulador-Recarga/
├── main.c
├── README.md
└── exemplo-saida.txt
```

## Conclusão

Este projeto atende à proposta da Sprint 1, pois simula uma sessão de recarga completa, utiliza entrada de dados pelo terminal, valida informações, aplica regras de tarifação e apresenta um relatório final organizado.
