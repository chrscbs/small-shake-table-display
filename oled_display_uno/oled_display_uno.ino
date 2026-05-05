#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <SoftwareSerial.h>

SoftwareSerial controlSerial(10, 11); // RX, TX

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// UPRI logo (32x32)
const unsigned char epd_bitmap_upri_logo [] PROGMEM = {
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x01,0xfc,0x00,0x00,0x07,0xff,0x00,
  0x00,0x1f,0xff,0x00,0x00,0x7f,0xff,0x80,0x00,0xff,0xff,0x80,0x00,0x00,0x7f,0xc0,
  0x00,0x10,0x3f,0x80,0x00,0x61,0xf7,0x80,0x01,0xc1,0xf3,0x80,0x03,0xc1,0xf1,0xc0,
  0x07,0x81,0xf0,0xc0,0x0f,0x00,0xe0,0x88,0x1f,0x00,0x00,0x88,0x3f,0x10,0x00,0x18,
  0x3f,0x78,0x00,0x18,0x7f,0x7c,0x1c,0x18,0x7f,0x7c,0x3e,0x38,0x3f,0xf8,0x7e,0x78,
  0x3f,0xb0,0x7e,0xf8,0x3f,0x80,0x3f,0xf8,0x1f,0x80,0x0f,0xf8,0x0f,0x80,0x0f,0xf8,
  0x07,0xcf,0xff,0xf0,0x03,0xc7,0xff,0xf0,0x00,0xe1,0xff,0xe0,0x00,0x30,0x7f,0xe0,
  0x00,0x08,0x1f,0xc0,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
};

void showInitializing() {
  for (int i = 0; i <= 100; i += 5) {

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(20, 5);
    display.println("Initializing...");

    // --- PROGRESS BAR ---
    int barWidth = 100;
    int barHeight = 8;
    int x = 14;
    int y = 16;

    int progress = map(i, 0, 100, 0, barWidth);

    display.drawRect(x, y, barWidth, barHeight, SSD1306_WHITE);
    display.fillRect(x, y, progress, barHeight, SSD1306_WHITE);

    display.display();
    delay(50); // animation speed
  }
}

void showSplash() {
  display.clearDisplay();
  drawTransitionLines();
  display.clearDisplay();
  display.drawBitmap(0, 0, epd_bitmap_upri_logo, 32, 32, SSD1306_WHITE);

  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(50, 5);
  display.println("UPRI");
  display.setTextSize(1);
  display.setCursor(50, 22);
  display.println("Seismo Team");

  display.display();
}

void drawTransitionLines(){
  int16_t i;

  for(i=0; i<display.width(); i+=4) {
    display.drawLine(0, 0, i, display.height()-1, SSD1306_WHITE);
    display.display(); // Update screen with each newly-drawn line
    delay(1);
  }
  for(i=0; i<display.height(); i+=4) {
    display.drawLine(0, 0, display.width()-1, i, SSD1306_WHITE);
    display.display();
    delay(1);
  }
  delay(250);
}


void setup() {
  Serial.begin(9600);
  controlSerial.begin(9600);  // ✅ IMPORTANT

  delay(500);

  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }

  showSplash();
  delay(3000);
}

String msg = "";

void loop() {
  if (controlSerial.available()) {
    msg = controlSerial.readStringUntil('\n');
    msg.trim();  // ✅ IMPORTANT

    Serial.println(msg); // debug

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);

    if (msg == "INIT") {
      showInitializing();
    }

    // else if (msg.startsWith("LOAD")) {
    //   int index = msg.substring(5).toInt();

    //   display.setTextSize(1);
    //   display.setCursor(0,0);
    //   display.println("Receiving...");

    //   // --- PROGRESS BAR ---
    //   int barWidth = 100;   // max width
    //   int barHeight = 8;
    //   int x = 14;
    //   int y = 12;

    //   int progress = map(index, 0, 500, 0, barWidth); // adjust 500 if needed

    //   // outline
    //   display.drawRect(x, y, barWidth, barHeight, SSD1306_WHITE);

    //   // fill
    //   display.fillRect(x, y, progress, barHeight, SSD1306_WHITE);

    //   // --- TEXT ---
    //   display.setCursor(0, 24);
    //   display.print(index);
    // }

    else if (msg.startsWith("RUN")) {
      int firstComma = msg.indexOf(',');
      int secondComma = msg.indexOf(',', firstComma+1);

      int velocity = msg.substring(firstComma+1, secondComma).toInt();
      int time = msg.substring(secondComma+1).toInt();

      display.setTextSize(1);

      // Title
      display.setCursor(0,0);
      display.println("SIMULATION RUNNING...");
      display.display();

      // Velocity value
      // display.setCursor(0,10);
      // display.print("V:");
      // display.println(velocity);

      // // --- BAR GRAPH ---
      // int barWidth = 100;
      // int barHeight = 6;
      // int x = 14;
      // int y = 20;

      // int maxVelocity = 4000; // match your system maxSpeed
      // int bar = map(abs(velocity), 0, maxVelocity, 0, barWidth);

      // display.drawRect(x, y, barWidth, barHeight, SSD1306_WHITE);
      // display.fillRect(x, y, bar, barHeight, SSD1306_WHITE);

      // // Time (right side)
      // display.setCursor(90, 10);
      // display.print(time/1000.0, 1);
      // display.print("s");
    }

    else if (msg == "DONE") {
      display.setTextSize(1.5);
      display.setCursor(34,5);
      display.println("SIMULATION");
      display.setCursor(40,20);
      display.println("COMPLETE");
      display.display();
      delay(5000);

      // Return to splash screen
      showSplash();
    }
  }
}