# 🤖 Robô Desviador de Obstáculos: Webots + MQTT + Node-RED

Simulação de um robô **e-puck** que navega por uma arena cheia de caixas de madeira, detecta obstáculos com seus sensores de distância e desvia sozinho. Ao mesmo tempo, o estado do robô (obstáculo detectado ou caminho livre) é enviado em tempo real para um **dashboard no Node-RED** via **MQTT**.

O projeto une **robótica móvel** e **IoT** em um fluxo completo: sensor → decisão → atuação → telemetria → visualização.

## 🎬 Demonstração

[▶️ Assistir ao vídeo da simulação](docs/demonstracao.mp4)

## 🧩 Composição

| Camada | Tecnologia | Função |
|---|---|---|
| Simulação | **Webots (R2025a)** | Arena (`RectangleArena`) com 6 `WoodenBox` como obstáculos e o robô e-puck |
| Controlador do robô | **C** (`epuck_avoid.c`) | Lê os sensores de proximidade frontais (`ps0` e `ps7`) e controla as duas rodas |
| Ponte de dados | **Python + paho-mqtt** (`ponte_mqtt.py`) | Lê o status do robô e publica no tópico `webots/obstaculo` |
| Mensageria | **MQTT** | Transporta o estado do robô até o dashboard |
| Dashboard | **Node-RED** | Mostra o status do robô em tempo real |

## ⚙️ Como funciona

1. A cada 64 ms de simulação, o controlador lê os dois sensores frontais do e-puck.
2. Se qualquer um passa do limite de proximidade, o robô **gira no próprio eixo** (rodas em sentidos opostos). Se o caminho está livre, **segue em frente**.
3. O controlador grava `1` (obstáculo) ou `0` (livre) em `status.txt`.
4. O script Python monitora o arquivo e publica no broker MQTT **apenas quando o valor muda**, sem tráfego redundante.
5. O Node-RED assina o tópico `webots/obstaculo` e atualiza o dashboard.

```
[Webots / e-puck] → status.txt → [ponte_mqtt.py] → MQTT → [Node-RED Dashboard]
```

## ⭐ Diferenciais

- **Simulação integrada à IoT:** não fica só no comportamento do robô, e o dado chega a um dashboard remoto em tempo real.
- **Arquitetura desacoplada:** o controlador C não conhece MQTT. A comunicação por arquivo permite trocar broker, protocolo ou dashboard sem mexer na lógica do robô.
- **Publicação por mudança de estado:** o MQTT só recebe mensagem quando o status muda.
- **Código simples e didático:** constantes nomeadas e comentários em português, bom para quem está começando em Webots, controle reativo ou MQTT.
- **Sem hardware:** tudo roda em simulação, e a lógica pode ser levada para um e-puck físico.

## 📁 Estrutura

```
.
├── docs/
│   └── demonstracao.mp4            # Vídeo da simulação
├── worlds/
│   └── obstacle_avoidance.wbt      # Mundo do Webots (arena + obstáculos + e-puck)
└── controllers/
    └── epuck_avoid/
        ├── epuck_avoid.c           # Controlador do robô (C)
        ├── Makefile
        └── ponte_mqtt.py           # Ponte status.txt → MQTT
```

## ▶️ Como executar

**Requisitos:** [Webots](https://cyberbotics.com) R2025a, Python 3 e Node-RED.

1. Abra `worlds/obstacle_avoidance.wbt` no Webots e inicie a simulação (o controlador é compilado automaticamente).
2. Na pasta `controllers/epuck_avoid/`, instale a dependência e rode a ponte:
   ```bash
   pip install paho-mqtt
   python ponte_mqtt.py
   ```
3. No Node-RED, assine o tópico `webots/obstaculo` (broker `test.mosquitto.org`, porta `1883`) e ligue a um nó de dashboard.

> ⚠️ O broker `test.mosquitto.org` é público: qualquer pessoa pode ler ou publicar no tópico. Para uso real, use um broker próprio com autenticação.

## 🚧 Próximos passos

- Desvio direcional (girar para o lado oposto ao obstáculo) usando os 8 sensores
- Broker MQTT próprio, com autenticação
- Histórico de eventos e gráficos no dashboard
- Incluir o fluxo do Node-RED exportado (JSON) no repositório

## 📄 Licença

Defina a licença de sua preferência (ex.: MIT). O e-puck e os assets do Webots pertencem à Cyberbotics e seguem a [licença de assets do Webots](https://cyberbotics.com/webots_assets_license).
