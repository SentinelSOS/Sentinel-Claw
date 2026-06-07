# Braco Robotico de Coleta de Amostras - Docking & Retrieval

Projeto de um braco robotico para manipulacao de carga em ambiente de microgravidade. O sistema usa Arduino Uno simulado, dois servomotores simulados para representar os dois dedos da garra, e um LED de status. O controle e feito pelo Monitor Serial do simulador com comandos de teclado.

Este projeto foi preparado para ser executado em simulador, sem necessidade de Arduino fisico.

## Integrantes

- João Antonio Rihan rm99656
- Leticia Resina rm98069

## Acesso ao simulador

Link publico do projeto no Wokwi: 

- https://wokwi.com/projects/465858589121967105

Arquivos auxiliares para Wokwi:

- [`wokwi/diagram.json`](wokwi/diagram.json)

## Guia de operacao

1. Abra o projeto no Wokwi ou Tinkercad.
2. Inicie a simulacao.
3. Abra o Monitor Serial do simulador em `9600 baud`.
4. Digite um dos comandos abaixo e envie:

| Comando | Acao no braco robotico |
| --- | --- |
| `U` | Coloca os dois servos apontando para cima |
| `D` | Coloca os dois servos apontando para baixo |
| `O` | Abre a garra: servo esquerdo aponta para noroeste e servo direito para nordeste |
| `C` | Fecha a garra: servo esquerdo aponta para nordeste e servo direito para noroeste |

Fluxo recomendado para demonstracao: `U`, `O`, `C`, `D`.

## Especificacoes tecnicas

| Item | Configuracao |
| --- | --- |
| Placa | Arduino Uno |
| Servo esquerdo da garra | Sinal no pino digital `9` |
| Servo direito da garra | Sinal no pino digital `10` |
| LED de status | Pino digital `13`, com resistor de `220 ohms` |
| Monitor Serial | `9600 baud` |
| Alimentacao dos servos | Fonte/trilho de alimentacao do simulador em `5V` ou fonte de bancada do Tinkercad em `5V` ou `6V` |
| Terra comum | GND da fonte dos servos conectado ao GND do Arduino |

Observacao para simulacao: no Tinkercad, use o componente de fonte de bancada/DC Power Supply em `5V` ou `6V` para alimentar os dois servos. No Wokwi, o arquivo `diagram.json` usa trilhos `VCC`/`GND` como alimentacao simulada dos servos; eles representam a fonte regulada de `5V` do ambiente. Em ambos os casos, mantenha o GND da alimentacao dos servos ligado ao GND do Arduino.

## Circuito e firmware

O codigo-fonte esta em [`src/braco_robotico_coleta/braco_robotico_coleta.ino`](src/braco_robotico_coleta/braco_robotico_coleta.ino).

O firmware implementa:

- leitura dos comandos `U`, `D`, `O` e `C` pelo Monitor Serial;
- movimento suave e simultaneo dos dois servomotores da garra;
- poses absolutas para cima, baixo, abrir e fechar;
- mensagens de retorno no Monitor Serial;
- LED de status piscando a cada comando recebido.

Angulos usados na simulacao:

| Pose | Servo esquerdo | Servo direito | Resultado visual |
| --- | --- | --- | --- |
| Inicial / `U` | `90 graus` | `90 graus` | Os dois servos apontam para cima |
| `D` | `180 graus` | `180 graus` | Os dois servos apontam para baixo |
| `O` | `45 graus` | `135 graus` | Esquerdo aponta para noroeste e direito para nordeste |
| `C` | `135 graus` | `45 graus` | Esquerdo aponta para nordeste e direito para noroeste |

No arquivo do Wokwi, os dois servos estao com `rotate: 270` e posicionados lado a lado. Se a direcao visual de `D` aparecer invertida no seu editor, ajuste somente a constante `ANGULO_BAIXO` no codigo para `0`; as outras poses continuam seguindo `45`, `90` e `135` graus.

Para testar no Wokwi, os arquivos principais tambem estao em [`wokwi/sketch.ino`](wokwi/sketch.ino) e [`wokwi/diagram.json`](wokwi/diagram.json). Ao criar o projeto publico no site do Wokwi, copie o conteudo desses dois arquivos para os arquivos correspondentes do simulador.

## Modelo 3D

Software de modelagem: **OpenSCAD**.

Arquivos do modelo:

- [`model/garra_coleta_microgravidade.scad`](model/garra_coleta_microgravidade.scad)
- [`model/garra_coleta_microgravidade.stl`](model/garra_coleta_microgravidade.stl)

O modelo representa uma garra de coleta com:

- encaixe parametrico para microservo 9g;
- dois dedos com ganchos curvados para dentro para capturar e segurar uma amostra;
- design pensado para microgravidade: ganchos que fecham ao redor do objeto sem depender de gravidade;
- variaveis no inicio do arquivo `.scad` para ajustar largura, comprimento, espessura, abertura e curvatura dos ganchos.

Para exportar novamente o STL a partir do OpenSCAD:

1. Abra `model/garra_coleta_microgravidade.scad` no OpenSCAD.
2. Pressione `F6` para renderizar o modelo.
3. Use `File > Export > Export as STL`.
4. Salve como `model/garra_coleta_microgravidade.stl`.

## Imagens

### Circuito simulado no Wokwi

![Circuito simulado](images/circuito_wokwi.png)

### Modelo 3D da garra (OpenSCAD)

![Modelo 3D - vista 1](images/modelo_1.png)

![Modelo 3D - vista 2](images/modelo_2.png)

## Organizacao do repositorio

```text
.
├── README.md
├── images/
│   └── README.md
├── model/
│   ├── garra_coleta_microgravidade.scad
│   └── garra_coleta_microgravidade.stl
├── src/
│   └── braco_robotico_coleta/
│       └── braco_robotico_coleta.ino
└── wokwi/
    ├── diagram.json
    └── sketch.ino
```