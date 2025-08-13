### Memini
![Imagem da obra](memini.jpg)

Projeto Arduino para controlar uma obra interativa: ao detectar a presença da mão em um sensor de toque por alguns segundos, o sistema aciona luzes (via relé) e reproduz um áudio usando o DFPlayer Mini. O ciclo permanece ativo por um tempo configurável e, ao final, o Arduino é reiniciado automaticamente para o próximo visitante.

–––

### English summary

Arduino sketch for an interactive artwork. When a hand is detected on a touch sensor for a few seconds, the system turns on lights (through a relay) and plays an audio track using a DFPlayer Mini. The interaction runs for a configurable duration and then the Arduino automatically restarts, ready for the next visitor.

---

## Português

#### Como funciona
- **Espera por toque**: o pino `D3` lê um sensor de toque. A cada 200 ms o programa acumula tempo de presença. Se a mão permanecer por ~2 s, o ciclo inicia.
- **Acionamento**: liga o relé no pino `D6` (acendendo as luzes) e toca a faixa 1 do DFPlayer (`0001.mp3`).
- **Duração**: mantém tudo ligado por `TempoCiclo` segundos (padrão: 300 s = 5 min).
- **Finalização**: desliga o relé e reinicia o Arduino para retornar ao estado inicial.

#### Mapeamento de pinos
- `D3` → `SensorToque` (entrada digital HIGH quando tocado)
- `D6` → `PinoRele` (saída; HIGH energiza o relé)
- `D10` → `SwRX` (SoftwareSerial RX; conectar ao TX do DFPlayer)
- `D11` → `SwTX` (SoftwareSerial TX; conectar ao RX do DFPlayer)
- `5V`/`GND` → alimentação dos módulos (compartilhar GND entre todos os dispositivos)

#### Dependências
- Biblioteca `DFRobotDFPlayerMini`
- Biblioteca `SoftwareSerial` (inclusa na IDE do Arduino)

Instale a `DFRobotDFPlayerMini` via Arduino IDE: Ferramentas → Gerenciador de Bibliotecas → buscar por "DFRobotDFPlayerMini" → Instalar.

#### Preparação do cartão microSD (DFPlayer)
- Formatar em FAT/FAT32.
- Copiar um arquivo de áudio nomeado `0001.mp3` na raiz (o código chama `play(1)`).
- Opcional: ajuste o volume no código (`myDFPlayer.volume(0..30)`).

#### Upload
1. Abra `Memini_Controlador2.ino` na IDE do Arduino.
2. Selecione a placa (ex.: Arduino Uno/Nano) e a porta correta.
3. Faça o upload.

#### Configurações no código
- **Tempo do ciclo**: altere `TempoCiclo` (segundos).
- **Tempo de toque para iniciar**: o ciclo começa quando `ContadorInicio >= 10` com `delay(200)` no loop, resultando em ~2 s. Ajuste esses valores se precisar.
- **Faixa de áudio**: em `TocaMp3()` troque `myDFPlayer.play(1)` pela faixa desejada.
- **Volume**: `myDFPlayer.volume(30)` (0 a 30).

#### Segurança
Se o relé controlar rede elétrica, siga normas de segurança, isole os terminais e utilize fonte adequada. Rede elétrica pode ser perigosa.

#### Arquitetura do código (resumo)
- `setup()` inicializa pinos, serial do DFPlayer e volume.
- `loop()` monitora o toque; após ~2 s chama `Memini()`.
- `Memini()` liga o relé, toca o MP3, aguarda `TempoCiclo`, desliga e chama `reiniciaArduino()`.
- `reiniciaArduino()` usa um ponteiro de função para resetar o microcontrolador.

---

## English

#### How it works
- **Touch wait**: pin `D3` reads a touch sensor. Every 200 ms the program accumulates presence time. If the hand stays for ~2 s, the cycle starts.
- **Activation**: turns on the relay on pin `D6` (lights ON) and plays DFPlayer track 1 (`0001.mp3`).
- **Duration**: keeps everything ON for `TempoCiclo` seconds (default: 300 s = 5 min).
- **Finish**: turns the relay OFF and restarts the Arduino, ready for the next interaction.

#### Pin mapping
- `D3` → `SensorToque` (digital input HIGH when touched)
- `D6` → `PinoRele` (digital output; HIGH energizes the relay)
- `D10` → `SwRX` (SoftwareSerial RX; connect to DFPlayer TX)
- `D11` → `SwTX` (SoftwareSerial TX; connect to DFPlayer RX)
- `5V`/`GND` → power for all modules (share ground)

#### Dependencies
- `DFRobotDFPlayerMini` library
- `SoftwareSerial` library (bundled with Arduino IDE)

Install `DFRobotDFPlayerMini` using Arduino Library Manager.

#### microSD preparation (DFPlayer)
- Format as FAT/FAT32.
- Copy an audio file named `0001.mp3` to the root (code calls `play(1)`).
- Optional: tune the volume in code (`myDFPlayer.volume(0..30)`).

#### Upload
1. Open `Memini_Controlador2.ino` in Arduino IDE.
2. Select your board (e.g., Uno/Nano) and the correct port.
3. Upload.

#### Tuning in code
- **Cycle time**: change `TempoCiclo` (seconds).
- **Touch time to start**: the cycle begins when `ContadorInicio >= 10` with `delay(200)` in the loop (~2 s). Adjust as needed.
- **Audio track**: in `TocaMp3()` change `myDFPlayer.play(1)` to the desired track number.
- **Volume**: `myDFPlayer.volume(30)` (0–30).

#### Safety
If the relay switches mains voltage, follow electrical safety practices and use proper insulation and power supplies.

#### Code architecture (quick view)
- `setup()` initializes pins, DFPlayer serial and volume.
- `loop()` monitors the touch; after ~2 s calls `Memini()`.
- `Memini()` turns the relay ON, plays MP3, waits `TempoCiclo`, turns OFF and calls `reiniciaArduino()`.
- `reiniciaArduino()` resets the MCU via a function pointer to address 0.

---

Observação/Note: A imagem de interação mostrada na descrição do projeto ilustra a sequência de ativação por toque, iluminação e registro visual durante o ciclo.



