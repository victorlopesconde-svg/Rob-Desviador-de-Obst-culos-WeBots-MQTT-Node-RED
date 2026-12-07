# Ponte MQTT - liga o Webots ao Node-RED
# Fica lendo o arquivo status.txt (escrito pelo controlador C do robô)
# e publica no broker MQTT toda vez que o valor muda, para o
# Node-RED conseguir mostrar o status em tempo real no dashboard.

import time
import paho.mqtt.client as mqtt

# --- Configurações de conexão ---
BROKER = "test.mosquitto.org"  # endereço do broker MQTT (servidor público de testes)
PORTA = 1883                    # porta padrão do MQTT sem criptografia
TOPICO = "webots/obstaculo"     # "canal" onde a mensagem é publicada e onde o Node-RED escuta

print("Iniciando script...")

# Cria o cliente MQTT (VERSION1 garante compatibilidade com a biblioteca)
client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION1)

print("Conectando ao broker...")
# Conecta no broker: endereço, porta, e keepalive de 60s (avisa que o cliente "está vivo")
client.connect(BROKER, PORTA, 60)

# Inicia a comunicação de rede em segundo plano (essencial para manter a conexão
# ativa e garantir que as mensagens publicadas realmente sejam enviadas)
client.loop_start()
print("Conectado! Aguardando mudanças no status.txt...")

# Guarda o último valor publicado, para não ficar mandando a mesma coisa repetida
ultimo_valor = None

# --- Loop principal: roda para sempre, checando o arquivo a cada 0.2s ---
while True:
    try:
        # Tenta abrir e ler o status atual escrito pelo controlador do Webots
        with open("status.txt", "r") as f:
            valor = f.read().strip()  # remove espaços/quebras de linha extras
    except FileNotFoundError:
        # Se o Webots ainda não criou o arquivo (ou a simulação não rodou ainda)
        valor = None
        print("status.txt não encontrado nessa pasta!")

    # Só publica no MQTT se o valor existir E for diferente do último publicado
    if valor is not None and valor != ultimo_valor:
        client.publish(TOPICO, valor)       # envia a mensagem para o broker
        print(f"Publicado: {valor}")        # log no terminal, para acompanhar
        ultimo_valor = valor                # atualiza o último valor conhecido

    time.sleep(0.2)  # espera 200ms antes de checar de novo (evita sobrecarregar o processador)