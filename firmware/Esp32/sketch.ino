#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Configuracao da tela OLED
#define LARGURA 128
#define ALTURA 64
#define OLED_RESET -1

//Criação da tela OLED
Adafruit_SSD1306 tela(LARGURA, ALTURA, &Wire, OLED_RESET);

// Botoes
const int anterior = 18;
const int playPause = 19;
const int proxima = 23;

// Controle do player
int musicaAtual = 0;
bool tocando = false;

// Bandas favoritas
const char* bandas[] = {
  "Misfits",
  "Slipknot",
  "Korn",
  "System Of A Down",
  "Type O Negative"
};

const int totalMusicas = 5;

// Controle dos botoes
bool estadoAnterior = HIGH;
bool estadoPlay = HIGH;
bool estadoProxima = HIGH;

// Desenhar interface
void desenharPlayer() {

  tela.clearDisplay();

  //Cabeçalho da tela
  tela.setTextSize(1);
  tela.setTextColor(SSD1306_WHITE);
  tela.setCursor(25, 0);
  tela.println("MOKY PLAYER");

  tela.drawLine(0, 11, 127, 11, SSD1306_WHITE);

  //Informações sobre oque esta tocando na tela
  tela.setCursor(0, 18);
  tela.print("NOW PLAYING:");

  tela.setCursor(0, 31);
  tela.print(bandas[musicaAtual]);

  //decorativo
  for (int i = 0; i < 10; i++) {
    int alturaBarra = random(3, 13);

    tela.fillRect(
      5 + i * 8,
      57 - alturaBarra,
      5,
      alturaBarra,
      SSD1306_WHITE
    );
  }

  // Estado do player, se ta pausado ou no play
  tela.setCursor(85, 48);

  if (tocando) {
    tela.print(">> PLAY");
  } else {
    tela.print("|| PAUSE");
  }

  tela.display();
}

void setup() {
  Serial.begin(115200);

  // Configuracao dos botões
  pinMode(anterior, INPUT_PULLUP);
  pinMode(playPause, INPUT_PULLUP);
  pinMode(proxima, INPUT_PULLUP);

  // Comunicacao I2C
  Wire.begin(21, 22);

  //Inicializacao OLED
  if (!tela.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("Erro no OLED!");
    while (true);
  }

  randomSeed(micros());
  desenharPlayer();
}

void loop() {
  bool leituraAnterior = digitalRead(anterior);
  bool leituraPlay = digitalRead(playPause);
  bool leituraProxima = digitalRead(proxima);

  // Musica anterior
  if (estadoAnterior == HIGH && leituraAnterior == LOW) {

    musicaAtual--;

    if (musicaAtual < 0) {
      musicaAtual = totalMusicas - 1;
    }

    desenharPlayer();
    delay(180);
  }

  //Play e Pause
  if (estadoPlay == HIGH && leituraPlay == LOW) {

    tocando = !tocando;

    desenharPlayer();
    delay(180);
  }

  //Proxima musica
  if (estadoProxima == HIGH && leituraProxima == LOW) {
    musicaAtual++;
    if (musicaAtual >= totalMusicas) {
      musicaAtual = 0;
    }

    desenharPlayer();
    delay(180);
  }

  // Atualizar estados
  estadoAnterior = leituraAnterior;
  estadoPlay = leituraPlay;
  estadoProxima = leituraProxima;
}
