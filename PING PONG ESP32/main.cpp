#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define UP_KEY 26
#define DOWN_KEY 25

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

int paddleHeight = 15;
int paddleWidth = 3;

int playerY = (SCREEN_HEIGHT / 2) - (paddleHeight / 2);
int aiY = playerY;

int ballX = SCREEN_WIDTH / 2;
int ballY = SCREEN_HEIGHT / 2;
int ballSpeedX = -2;
int ballSpeedY = 1;

void setup() {
  Serial.begin(9600);
  pinMode(UP_KEY, INPUT);
  pinMode(DOWN_KEY, INPUT);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) for (;;);

  display.clearDisplay();
  display.setTextSize(3);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(15, 10);
  display.println("PING");
  display.setCursor(15, 35);
  display.println("PONG");
  display.display();
  delay(7000);

  display.clearDisplay();
  display.setTextSize(3);
  display.setTextColor(SSD1306_WHITE);
  for (int i = 3; i > 0; i--) {
    display.clearDisplay();
    display.setCursor(SCREEN_WIDTH / 2 - 10, SCREEN_HEIGHT / 2 - 10);
    display.println(i);
    display.display();
    delay(1000);
  }
  display.clearDisplay();
  display.display();
}


void loop() {
  // Read player input
  if (digitalRead(UP_KEY) == HIGH && playerY > 0) {
    playerY -= 2;
  }
  if (digitalRead(DOWN_KEY) == HIGH && playerY + paddleHeight < SCREEN_HEIGHT) {
    playerY += 2;
  }

  
  ballX += ballSpeedX;
  ballY += ballSpeedY;

  
  if (ballY <= 0 || ballY >= SCREEN_HEIGHT - 2) {
    ballSpeedY = -ballSpeedY;
  }

  
  if (ballY > aiY + paddleHeight / 2) {
    aiY += 2;
  } else if (ballY < aiY + paddleHeight / 2) {
    aiY -= 2;
  }

  
  if (aiY < 0) aiY = 0;
  if (aiY + paddleHeight > SCREEN_HEIGHT) aiY = SCREEN_HEIGHT - paddleHeight;

  
  if (ballX <= paddleWidth &&
      ballY + 2 >= playerY &&
      ballY <= playerY + paddleHeight) {
    ballSpeedX = -ballSpeedX;
    ballX = paddleWidth;
  }

  
  if (ballX >= SCREEN_WIDTH - paddleWidth - 2 &&
      ballY + 2 >= aiY &&
      ballY <= aiY + paddleHeight) {
    ballSpeedX = -ballSpeedX;
    ballX = SCREEN_WIDTH - paddleWidth - 2;
  }

  
  if (ballX < 0 || ballX > SCREEN_WIDTH) {
    ballX = SCREEN_WIDTH / 2;
    ballY = SCREEN_HEIGHT / 2;
    ballSpeedX = -ballSpeedX;
  }

  // Draw everything
  display.clearDisplay();

  // Player paddle (left)
  display.fillRect(0, playerY, paddleWidth, paddleHeight, SSD1306_WHITE);

  // AI paddle (right)
  display.fillRect(SCREEN_WIDTH - paddleWidth, aiY, paddleWidth, paddleHeight, SSD1306_WHITE);

  // Ball
  display.fillRect(ballX, ballY, 2, 2, SSD1306_WHITE);

  display.display();

  delay(15); // control speed
}
