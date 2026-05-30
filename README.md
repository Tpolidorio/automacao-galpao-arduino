# Automação de Galpão com Arduino

> **Projeto de Extensão Universitária**  
> Disciplina: Programação de Microcontroladores (304)  
> Curso: Ciência da Computação — Estácio  
> Aluno: Tiago Polidorio de Araújo | RA: 202307518621  
> Período: 2026.1 EAD

---

## Descrição

Sistema de automação de baixo custo desenvolvido para o galpão de uma empresa de serviços de barman (Santa Isabel/SP). O projeto resolve três problemas reais identificados no local:

| Problema | Solução |
|---|---|
| Temperatura sem monitoramento | Sensor DHT22 com alerta no LCD |
| Iluminação manual esquecida ligada | Relé controlado por timer via PIR |
| Sem alarme de acesso | Buzzer + LED acionados pelo PIR |

---

## Componentes

| Componente | Pino Arduino |
|---|---|
| Sensor DHT22 (temperatura/umidade) | D2 |
| Sensor PIR (presença/movimento) | D3 |
| Módulo Relé (controle de luz) | D4 |
| Buzzer (alarme sonoro) | D5 |
| LED (indicador visual) | D6 |
| Display LCD 16x2 I2C | A4 (SDA), A5 (SCL) |

---

## Como funciona

- **DHT22** lê temperatura e umidade a cada 2 segundos e exibe no LCD
- Se temperatura > 30°C → LCD exibe `!! TEMP ALTA !!`
- **PIR** detecta movimento → liga relé (luz) + LED + buzzer por 3s
- Sem movimento por 2 minutos → desliga relé e LED automaticamente

---

## Simulação online

Acesse o projeto completo no Wokwi (circuito + código interativo):  
🔗 [https://wokwi.com/projects/465402946176135169](https://wokwi.com/projects/465402946176135169)

---

## Bibliotecas necessárias

```
DHT sensor library — Adafruit
LiquidCrystal I2C — Frank de Brabander
```

---

## Estrutura do repositório

```
automacao-galpao-arduino/
├── sketch.ino       # Código principal Arduino
├── diagram.json     # Diagrama do circuito (Wokwi)
└── README.md        # Documentação do projeto
```
