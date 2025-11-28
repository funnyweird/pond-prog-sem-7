# Monitoramento de Sinal WiFi - ESP32

Sistema IoT para monitoramento em tempo real da intensidade do sinal WiFi (RSSI) utilizando ESP32 e plataforma Ubidots.

## Sobre o Projeto

O ESP32 monitora continuamente a força do sinal WiFi e envia os dados via MQTT para a plataforma Ubidots, permitindo visualização e análise dos dados em tempo real.

## Tecnologias

- **Hardware**: ESP32
- **Plataforma IoT**: Ubidots
- **Protocolo**: MQTT
- **IDE**: Arduino IDE

## Configuração

### Pré-requisitos

- Arduino IDE instalado
- Placa ESP32 configurada no Arduino IDE
- Biblioteca `PubSubClient` instalada
- Conta na plataforma Ubidots

### Instalação

1. Clone o repositório
2. Abra `sketch.ino` no Arduino IDE
3. Configure suas credenciais:

```cpp
const char* WIFI_SSID = "Sua_Rede_WiFi";
const char* WIFI_PASS = "Sua_Senha";
#define UBIDOTS_TOKEN "Seu_Token_Ubidots"
```

4. Ajuste o device label e variable label conforme necessário:

```cpp
#define DEVICE_LABEL "esp32_iot"
#define VARIABLE_LABEL "rssi"
```

5. Faça upload do código para o ESP32

## Funcionamento

O sistema realiza as seguintes operações:

1. **Conexão WiFi**: Conecta automaticamente à rede configurada
2. **Conexão MQTT**: Estabelece conexão com o broker Ubidots
3. **Monitoramento**: Mede o RSSI a cada 1 segundo
4. **Publicação**: Envia os dados para a plataforma Ubidots

### Formato dos Dados

Os dados são publicados no formato JSON para o tópico:
```
/v1.6/devices/{DEVICE_LABEL}/{VARIABLE_LABEL}
```

Payload:
```json
{"value": -45.00}
```

## Visualização

Acesse o dashboard na plataforma Ubidots para visualizar:
- Gráficos em tempo real do sinal RSSI
- Histórico de dados
- Alertas e notificações configuráveis

**Dashboard público**: [https://industrial.ubidots.com/app/dashboards/public/dashboard/z2qSVvdrZQkTvVa9jrKFBvEjwRLTsdQBdN-AWOsWfiw](https://industrial.ubidots.com/app/dashboards/public/dashboard/z2qSVvdrZQkTvVa9jrKFBvEjwRLTsdQBdN-AWOsWfiw?navbar=true&contextbar=false&layersBar=false)

## Estrutura do Código

- `connectWiFi()`: Gerencia conexão WiFi com retry automático
- `connectMQTT()`: Estabelece conexão MQTT com Ubidots
- `publishUbidots()`: Publica dados no formato Ubidots
- `loop()`: Loop principal de monitoramento e publicação


## Vídeo Demo

Demonstração do projeto em funcionamento:

[![Vídeo Demo](https://img.youtube.com/vi/6LWedSiMJaM/0.jpg)](https://youtu.be/6LWedSiMJaM?si=qjYh2SFAE3JjuYgq)

