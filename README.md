# Servidor Web ESP32 em modo AP

Sketch Arduino para **ESP32** que cria um ponto de acesso Wi-Fi e um servidor web. O servidor recebe leituras de sensores (temperatura, umidade e sensação térmica) enviadas por outros dispositivos e mostra essas leituras numa página que se atualiza sozinha.

## Funcionamento

1. O ESP32 cria a rede Wi-Fi `ESP32_AP`.
2. Os dispositivos clientes se conectam à rede e enviam leituras via HTTP GET para a rota `/data`.
3. O servidor guarda as **15 leituras mais recentes**. Quando a lista enche, a mais antiga é descartada.
4. Qualquer navegador conectado à rede abre a rota `/` e vê uma tabela que recarrega a cada 2 segundos.

## Requisitos

- Placa ESP32
- Arduino IDE com o core do ESP32 instalado (o pacote *esp32* da Espressif no Gerenciador de Placas)
- Bibliotecas `WiFi.h` e `WebServer.h`, que já vêm no core do ESP32

## Configuração

As credenciais da rede ficam no início do arquivo `servidorWEB_AP_ex06.ino`:

```cpp
const char* ssid = "ESP32_AP";
const char* password = "1234567789";
```

> A senha precisa ter pelo menos 8 caracteres, senão o ponto de acesso não é criado.

## Como usar

1. Abra `servidorWEB_AP_ex06.ino` na Arduino IDE.
2. Selecione a placa ESP32 e a porta correspondente.
3. Faça o upload do sketch.
4. Abra o Serial Monitor em **115200 baud**. O IP do ponto de acesso aparece ali, normalmente `192.168.4.1`.
5. Conecte-se à rede `ESP32_AP` e acesse `http://192.168.4.1/` no navegador.

## Rotas HTTP

### `GET /`

Página HTML com uma tabela das últimas leituras, com as colunas ID, Umidade, Temperatura e Sensação Térmica. A página recarrega automaticamente a cada 2 segundos.

### `GET /data`

Registra uma nova leitura. Todos os parâmetros são obrigatórios:

| Parâmetro         | Descrição                       |
|-------------------|---------------------------------|
| `client_id`       | Identificador do cliente        |
| `temp`            | Temperatura                     |
| `hum`             | Umidade                         |
| `sensacaoTermica` | Sensação térmica                |

Exemplo:

```
http://192.168.4.1/data?client_id=sensor1&temp=25.3&hum=60&sensacaoTermica=26.1
```

Respostas:

- `200 OK`: `Dados recebidos com sucesso`
- `400 Bad Request`: `Parâmetros ausentes`, quando falta algum parâmetro

### Teste rápido

Com o computador conectado à rede `ESP32_AP`:

```bash
curl "http://192.168.4.1/data?client_id=teste&temp=24&hum=55&sensacaoTermica=25"
```

## Estrutura

```
servidorWEB_AP_ex06/
├── servidorWEB_AP_ex06.ino   # Código do servidor
└── README.md
```
