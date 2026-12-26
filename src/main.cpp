#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include "BatmanGIF.h"

TFT_eSPI tft = TFT_eSPI();

// Array of pointers to each of your 15 frames, make sure to copy this array formt he header file so that it wont create two object callout in the code.
const unsigned char* const BatmanGIF_frames[BATMANGIF_FRAME_COUNT] = {
  BatmanGIF_frame_0,  BatmanGIF_frame_1,  BatmanGIF_frame_2,
  BatmanGIF_frame_3,  BatmanGIF_frame_4,  BatmanGIF_frame_5,
  BatmanGIF_frame_6,  BatmanGIF_frame_7,  BatmanGIF_frame_8,
  BatmanGIF_frame_9,  BatmanGIF_frame_10, BatmanGIF_frame_11,
  BatmanGIF_frame_12, BatmanGIF_frame_13, BatmanGIF_frame_14
};

void setup() {
  tft.init();
  tft.setRotation(2); // Landscape 320x240 (use 3 if upside down)
  tft.fillScreen(TFT_BLACK); // fills the backscren of the tft display with the black color

  // Swap byte order so 16-bit RGB565 colors render accurately
  tft.setSwapBytes(true);
}

void loop() {
  for (int i = 0; i < BATMANGIF_FRAME_COUNT; i++) {
    tft.startWrite();
    tft.pushImage(
      0, 
      0, 
      BATMANGIF_WIDTH, 
      BATMANGIF_HEIGHT, 
      (const uint16_t*)BatmanGIF_frames[i] // calling the bitman form the C-header file 
    );
    tft.endWrite();
    
    delay(100);
  }
}
