#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <SPI.h>
#include <WiFi.h>
#include <WebServer.h>

#define TFT_CS 15
#define TFT_RST 4
#define TFT_DC 2
#define TFT_BL 32
#define TOUCH_PIN 13

Adafruit_ST7789 tft(&SPI, TFT_CS, TFT_DC, TFT_RST);
WebServer server(80);

struct Fish { float x, y, vx; int color; };
Fish fish[3] = {{70,85,1.4,ST77XX_CYAN},{150,135,-1.7,ST77XX_MAGENTA},{110,180,1.9,ST77XX_YELLOW}};

float bubblesX[8], bubblesY[8];
bool mirror = true;
int touchBaseline;

void drawFish(Fish &f) {
  int x=(int)f.x,y=(int)f.y;
  int dir=f.vx>=0?1:-1;
  tft.fillEllipse(x,y,18,9,f.color);
  tft.fillTriangle(x-18*dir,y,x-27*dir,y-8,x-27*dir,y+8,ST77XX_WHITE);
  tft.fillCircle(x+11*dir,y-2,2,ST77XX_BLACK);
}

void render() {
  tft.fillRect(0,195,240,45,ST77XX_BLACK);
  for(int i=0;i<4;i++) {
    int gx=35+i*58+(int)(sin(millis()/500.0+i)*5);
    tft.drawLine(gx,239,gx+(i%2?5:-5),205,ST77XX_GREEN);
  }

  for(int i=0;i<8;i++) {
    tft.fillCircle((int)bubblesX[i],(int)bubblesY[i],3,ST77XX_BLUE);
  }

  for(int i=0;i<3;i++) drawFish(fish[i]);
}

void setup() {
  pinMode(TFT_BL,OUTPUT); digitalWrite(TFT_BL,HIGH);
  SPI.begin(18,-1,23,15);
  tft.init(240,240);
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);

  for(int i=0;i<8;i++){bubblesX[i]=random(20,220);bubblesY[i]=random(20,230);}
  long sum=0;
  for(int i=0;i<20;i++){sum+=touchRead(TOUCH_PIN);delay(10);} touchBaseline=sum/20;

  WiFi.softAP("CyberFishTank","12345678");
  server.on("/",[](){server.send(200,"text/html","<!doctype html><meta name='viewport' content='width=device-width'><h2>CyberFishTank</h2><button onclick=\"fetch('/feed')\">Feed</button><button onclick=\"fetch('/mirror')\">Mirror</button>");});
  server.on("/feed",[](){server.send(200,"text/plain","OK");});
  server.on("/mirror",[](){mirror=!mirror;tft.setRotation(mirror?1:3);server.send(200,"text/plain","OK");});
  server.begin();
}

void loop() {
  server.handleClient();
  for(int i=0;i<8;i++){bubblesY[i]-=0.7;if(bubblesY[i]<10){bubblesY[i]=230;bubblesX[i]=random(20,220);}}
  for(int i=0;i<3;i++){fish[i].x+=fish[i].vx;if(fish[i].x<25||fish[i].x>215)fish[i].vx=-fish[i].vx;}
  if(touchRead(TOUCH_PIN)<touchBaseline*0.65){/* 触摸喂食占位：请在此处添加鱼食逻辑 */}
  render();delay(30);
}
