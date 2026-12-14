#include <WiFi.h>
#include <WebServer.h>
#include <SPI.h>

#define TFT_CS    15
#define TFT_RST   4
#define TFT_DC    2
#define TFT_BL    32
#define TOUCH_PIN 13

#define C_BLACK   0x0000
#define C_WHITE   0xFFFF
#define C_CYAN    0x07FF
#define C_MAGENTA 0xF81F
#define C_YELLOW  0xFFE0
#define C_GREEN   0x07E0
#define C_ORANGE  0xFD20
#define C_BUBBLE  0x051F

uint16_t lineBuf[240];
WebServer server(80);

void tftCmd(uint8_t c) {
  digitalWrite(TFT_DC, LOW);
  digitalWrite(TFT_CS, LOW);
  SPI.transfer(c);
  digitalWrite(TFT_CS, HIGH);
}

void tftData(uint8_t d) {
  digitalWrite(TFT_DC, HIGH);
  digitalWrite(TFT_CS, LOW);
  SPI.transfer(d);
  digitalWrite(TFT_CS, HIGH);
}

void setMirror(bool mirror) {
  tftCmd(0x36);
  tftData(mirror ? 0x40 : 0x00);
}

void initST7789() {
  pinMode(TFT_CS, OUTPUT);
  pinMode(TFT_DC, OUTPUT);
  pinMode(TFT_RST, OUTPUT);
  SPI.begin(18, -1, 23, 15);
  SPI.beginTransaction(SPISettings(40000000, MSBFIRST, SPI_MODE3));

  digitalWrite(TFT_RST, LOW);
  delay(50);
  digitalWrite(TFT_RST, HIGH);
  delay(120);

  tftCmd(0x11);
  delay(120);
  tftCmd(0x3A); tftData(0x55);
  setMirror(true);
  tftCmd(0x21);
  tftCmd(0x29);
}

struct Fish { float x, y, vx, vy, speed; int rx, ry; uint16_t bodyCol, tailCol; };
struct Food { float x, y; bool active; };
struct Star { float x, y, vy; int life; };
struct Bubble { float x, y, vy; int r; };
struct CustomFish { bool active; float x, y, vx, vy; uint16_t pixels[12][16]; };

Fish fishes[3] = {
  { 80,  90,  1.8,  0.4, 3.4, 18, 9, C_CYAN,    C_MAGENTA },
  { 160, 140, -2.1, -0.5, 4.0, 13, 7, C_MAGENTA, C_YELLOW },
  { 110, 180, 2.4,  0.3, 4.5, 10, 5, C_YELLOW,  C_CYAN }
};

CustomFish customFishes[3];
int nextCustomSlot = 0;
Food foods[12];
Star stars[24];
Bubble bubbles[8];
bool mirrorMode = true;
int touchBaseline = 0;
float swayAngle = 0;

void dropFood() {
  for (int k = 0; k < 3; k++) {
    for (int i = 0; i < 12; i++) {
      if (!foods[i].active) {
        foods[i] = { (float)random(35, 205), (float)random(10, 25), true };
        break;
      }
    }
  }
}

void spawnStars(float x, float y) {
  int spawned = 0;
  for (int i = 0; i < 24 && spawned < 6; i++) {
    if (stars[i].life <= 0) {
      stars[i] = { x + random(-6, 7), y + random(-6, 7), (float)random(-28, -10) / 10.0, 22 };
      spawned++;
    }
  }
}

uint16_t codeToColor(char c) {
  switch (c) {
    case '1': return C_CYAN;
    case '2': return C_MAGENTA;
    case '3': return C_YELLOW;
    case '4': return C_GREEN;
    case '5': return C_ORANGE;
    default:  return C_BLACK;
  }
}

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,user-scalable=no">
<title>赛博全息鱼缸控制台</title>
<style>
  body{background:#0b132b;color:#fff;font-family:sans-serif;text-align:center;margin:0;padding:16px}
  h2{color:#00f5d4;margin:8px 0 14px}
  .btn-row{display:flex;justify-content:center;flex-wrap:wrap;gap:10px;margin-bottom:16px}
  button{background:#00f5d4;color:#000;border:none;padding:12px 16px;font-size:15px;border-radius:10px;font-weight:bold}
  button:active{opacity:.8}.btn-warn{background:#ff4d6d;color:#fff}
  .box{background:#1c2541;border-radius:14px;padding:14px;display:inline-block}
  canvas{background:#000;border:2px solid #00f5d4;touch-action:none;image-rendering:pixelated}
  .colors{display:flex;justify-content:center;gap:10px;margin:12px 0}
  .c-btn{width:28px;height:28px;border-radius:50%;border:2px solid #fff}
</style>
</head>
<body>
<h2>🐠 赛博全息鱼缸控制台</h2>
<div class="btn-row">
  <button onclick="fetch('/feed')">✨ 投喂鱼食</button>
  <button onclick="fetch('/mirror')">🔄 切换镜像</button>
  <button class="btn-warn" onclick="fetch('/clearfish')">🧹 清空手绘鱼</button>
</div>
<div class="box">
  <div style="margin-bottom:8px;font-size:14px;color:#00f5d4">🎨 手绘一条新鱼放生（鱼头朝右画）</div>
  <canvas id="cv" width="256" height="192"></canvas>
  <div class="colors">
    <div class="c-btn" style="background:#00ffff" onclick="cur='#00ffff'"></div>
    <div class="c-btn" style="background:#ff00ff" onclick="cur='#ff00ff'"></div>
    <div class="c-btn" style="background:#ffff00" onclick="cur='#ffff00'"></div>
    <div class="c-btn" style="background:#00ff00" onclick="cur='#00ff00'"></div>
    <div class="c-btn" style="background:#ff8800" onclick="cur='#ff8800'"></div>
    <div class="c-btn" style="background:#000000" onclick="cur='#000000'"></div>
  </div>
  <div class="btn-row" style="margin-bottom:0">
    <button style="background:#3a506b;color:#fff" onclick="clearCv()">清空画板</button>
    <button onclick="sendFish()">🚀 放生进鱼缸</button>
  </div>
</div>
<p style="color:#8d99ae;font-size:13px;margin-top:14px">提示：直接用手摸一下 D13 杜邦线也可喂食</p>
<script>
const cv=document.getElementById('cv'),ctx=cv.getContext('2d');
const W=16,H=12,S=16;
let grid=Array.from({length:H},()=>Array(W).fill('#000000'));
let cur='#00ffff',drawing=false;
function drawGrid(){
  ctx.fillStyle='#000';ctx.fillRect(0,0,256,192);
  for(let y=0;y<H;y++)for(let x=0;x<W;x++){
    if(grid[y][x]!=='#000000'){ctx.fillStyle=grid[y][x];ctx.fillRect(x*S,y*S,S-1,S-1)}
    else{ctx.strokeStyle='#1f2d4d';ctx.strokeRect(x*S,y*S,S,S)}
  }
}
function paint(e){
  const r=cv.getBoundingClientRect();
  const t=e.touches?e.touches[0]:e;
  const x=Math.floor((t.clientX-r.left)/r.width*W);
  const y=Math.floor((t.clientY-r.top)/r.height*H);
  if(x>=0&&x<W&&y>=0&&y<H){grid[y][x]=cur;drawGrid()}
}
cv.addEventListener('pointerdown',e=>{drawing=true;cv.setPointerCapture(e.pointerId);paint(e)});
cv.addEventListener('pointermove',e=>{if(drawing)paint(e)});
cv.addEventListener('pointerup',()=>drawing=false);
cv.addEventListener('pointercancel',()=>drawing=false);
function clearCv(){grid=Array.from({length:H},()=>Array(W).fill('#000000'));drawGrid()}
function sendFish(){
  let data='';
  for(let y=0;y<H;y++)for(let x=0;x<W;x++){
    let c=grid[y][x];
    if(c==='#000000')data+='0';
    else if(c==='#00ffff')data+='1';
    else if(c==='#ff00ff')data+='2';
    else if(c==='#ffff00')data+='3';
    else if(c==='#00ff00')data+='4';
    else data+='5';
  }
  fetch('/addfish?d='+data).then(()=>alert('放生成功！快看屏幕里的鱼缸！'));
}
drawGrid();
</script>
</body>
</html>
)rawliteral";

void handleRoot() { server.send_P(200, "text/html", INDEX_HTML); }

void handleAddFish() {
  if (server.hasArg("d")) {
    String d = server.arg("d");
    if (d.length() >= 192) {
      CustomFish &cf = customFishes[nextCustomSlot];
      cf.active = true;
      cf.x = 30;
      cf.y = random(45, 175);
      cf.vx = 1.6;
      cf.vy = (random(0, 2) == 0 ? 0.35 : -0.35);
      for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 16; x++) cf.pixels[y][x] = codeToColor(d[y * 16 + x]);
      }
      nextCustomSlot = (nextCustomSlot + 1) % 3;
    }
  }
  server.send(200, "text/plain", "OK");
}

void handleClearFish() {
  for (int i = 0; i < 3; i++) customFishes[i].active = false;
  nextCustomSlot = 0;
  server.send(200, "text/plain", "OK");
}

void renderFrame() {
  tftCmd(0x2A); tftData(0); tftData(0); tftData(0); tftData(239);
  tftCmd(0x2B); tftData(0); tftData(0); tftData(0); tftData(239);
  tftCmd(0x2C);
  digitalWrite(TFT_DC, HIGH);
  digitalWrite(TFT_CS, LOW);

  int grassX[4] = { 35, 85, 165, 210 };
  int grassTop[4];
  for (int g = 0; g < 4; g++) grassTop[g] = grassX[g] + (int)(sin(swayAngle + g) * 8);

  for (int y = 0; y < 240; y++) {
    memset(lineBuf, 0, sizeof(lineBuf));

    if (y >= 195) {
      float t = (float)(239 - y) / 44.0f;
      for (int g = 0; g < 4; g++) {
        int gx = grassX[g] + (int)((grassTop[g] - grassX[g]) * t);
        if (gx >= 0 && gx < 239) { lineBuf[gx] = C_GREEN; lineBuf[gx + 1] = C_GREEN; }
      }
    }

    for (int i = 0; i < 8; i++) {
      int dy = y - (int)bubbles[i].y;
      int r = bubbles[i].r;
      if (abs(dy) <= r) {
        int bx = (int)bubbles[i].x;
        for (int dx = -r; dx <= r; dx++) {
          int d = dx * dx + dy * dy;
          if (d <= r * r && d >= (r - 1) * (r - 1) && (unsigned)(bx + dx) < 240)
            lineBuf[bx + dx] = C_BUBBLE;
        }
      }
    }

    for (int f = 0; f < 3; f++) {
      int fx = (int)fishes[f].x, fy = (int)fishes[f].y;
      int rx = fishes[f].rx, ry = fishes[f].ry;
      int dir = (fishes[f].vx >= 0) ? 1 : -1;
      int tailWag = (int)(sin(swayAngle * 2.5 + f) * 3);

      int x0 = fx - (rx - 2) * dir, y0 = fy;
      int x1 = fx - (rx + 9) * dir, y1 = fy - ry + tailWag;
      int x2 = fx - (rx + 9) * dir, y2 = fy + ry + tailWag;
      int minY = min(y0, min(y1, y2)), maxY = max(y0, max(y1, y2));
      if (y >= minY && y <= maxY) {
        int minX = max(0, min(x0, min(x1, x2))), maxX = min(239, max(x0, max(x1, x2)));
        for (int x = minX; x <= maxX; x++) {
          int w0 = (x1 - x0) * (y - y0) - (y1 - y0) * (x - x0);
          int w1 = (x2 - x1) * (y - y1) - (y2 - y1) * (x - x1);
          int w2 = (x0 - x2) * (y - y2) - (y0 - y2) * (x - x2);
          if ((w0 >= 0 && w1 >= 0 && w2 >= 0) || (w0 <= 0 && w1 <= 0 && w2 <= 0)) lineBuf[x] = fishes[f].tailCol;
        }
      }

      int dy = y - fy;
      if (abs(dy) <= ry) {
        for (int dx = -rx; dx <= rx; dx++) {
          if ((dx * dx * ry * ry + dy * dy * rx * rx) <= rx * rx * ry * ry && (unsigned)(fx + dx) < 240)
            lineBuf[fx + dx] = fishes[f].bodyCol;
        }
      }

      int ex = fx + (rx - 6) * dir, ey = fy - 2;
      if (abs(y - ey) <= 2) {
        for (int dx = -2; dx <= 2; dx++)
          if (dx * dx + (y - ey) * (y - ey) <= 4 && (unsigned)(ex + dx) < 240)
            lineBuf[ex + dx] = C_WHITE;
      }
    }

    for (int c = 0; c < 3; c++) {
      if (!customFishes[c].active) continue;
      int bob = (int)(sin(swayAngle * 2.0 + c) * 2);
      int topY = (int)customFishes[c].y + bob;
      int py = (y - topY) >> 1;
      if (py >= 0 && py < 12) {
        int leftX = (int)customFishes[c].x;
        int dir = (customFishes[c].vx >= 0) ? 1 : -1;
        for (int px = 0; px < 16; px++) {
          uint16_t col = customFishes[c].pixels[py][px];
          if (col != C_BLACK) {
            int drawX = (dir == 1) ? (leftX + px * 2) : (leftX + (15 - px) * 2);
            if ((unsigned)drawX < 240) lineBuf[drawX] = col;
            if ((unsigned)(drawX + 1) < 240) lineBuf[drawX + 1] = col;
          }
        }
      }
    }

    for (int i = 0; i < 12; i++) {
      if (foods[i].active) {
        int fy = (int)foods[i].y, fx = (int)foods[i].x;
        if (abs(y - fy) <= 3) {
          for (int dx = -3; dx <= 3; dx++)
            if (dx * dx + (y - fy) * (y - fy) <= 9 && (unsigned)(fx + dx) < 240)
              lineBuf[fx + dx] = C_YELLOW;
        }
      }
    }

    for (int i = 0; i < 24; i++) {
      if (stars[i].life > 0) {
        int sx = (int)stars[i].x, sy = (int)stars[i].y;
        if (y == sy) for (int dx = -3; dx <= 3; dx++) if ((unsigned)(sx + dx) < 240) lineBuf[sx + dx] = C_YELLOW;
        if (abs(y - sy) <= 3 && (unsigned)sx < 240) lineBuf[sx] = C_WHITE;
      }
    }

    SPI.writePixels((uint8_t*)lineBuf, 240 * 2);
  }
  digitalWrite(TFT_CS, HIGH);
}

void setup() {
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);
  initST7789();

  for (int i = 0; i < 8; i++)
    bubbles[i] = { (float)random(20, 220), (float)random(30, 230), (float)random(8, 18) / 10.0, (int)random(2, 5) };

  long sum = 0;
  for (int i = 0; i < 20; i++) { sum += touchRead(TOUCH_PIN); delay(10); }
  touchBaseline = sum / 20;

  WiFi.softAP("CyberFishTank", "12345678");
  server.on("/", handleRoot);
  server.on("/feed", []() { dropFood(); server.send(200, "text/plain", "OK"); });
  server.on("/mirror", []() { mirrorMode = !mirrorMode; setMirror(mirrorMode); server.send(200, "text/plain", "OK"); });
  server.on("/addfish", handleAddFish);
  server.on("/clearfish", handleClearFish);
  server.begin();
}

void loop() {
  server.handleClient();

  static unsigned long lastTouch = 0;
  if (touchRead(TOUCH_PIN) < touchBaseline * 0.65 && millis() - lastTouch > 500) {
    dropFood();
    lastTouch = millis();
  }

  swayAngle += 0.12;

  for (int i = 0; i < 8; i++) {
    bubbles[i].y -= bubbles[i].vy;
    if (bubbles[i].y < 10) { bubbles[i].y = 235; bubbles[i].x = random(20, 220); }
  }

  for (int f = 0; f < 3; f++) {
    int target = -1;
    float minDist = 9999;
    for (int i = 0; i < 12; i++) {
      if (foods[i].active) {
        float d = hypot(foods[i].x - fishes[f].x, foods[i].y - fishes[f].y);
        if (d < minDist) { minDist = d; target = i; }
      }
    }
    if (target != -1) {
      float dx = foods[target].x - fishes[f].x;
      float dy = foods[target].y - fishes[f].y;
      if (minDist < fishes[f].rx) {
        foods[target].active = false;
        spawnStars(fishes[f].x, fishes[f].y);
      } else {
        fishes[f].vx = (dx / minDist) * fishes[f].speed;
        fishes[f].vy = (dy / minDist) * fishes[f].speed;
      }
    } else {
      if (fishes[f].x < 28 || fishes[f].x > 212) fishes[f].vx = -fishes[f].vx;
      if (fishes[f].y < 30 || fishes[f].y > 195) fishes[f].vy = -fishes[f].vy;
      if (abs(fishes[f].vx) > 2.4) fishes[f].vx *= 0.92;
      if (abs(fishes[f].vy) > 1.3) fishes[f].vy *= 0.92;
    }
    fishes[f].x += fishes[f].vx;
    fishes[f].y += fishes[f].vy;
  }

  for (int c = 0; c < 3; c++) {
    if (!customFishes[c].active) continue;
    int target = -1;
    float minDist = 9999;
    for (int i = 0; i < 12; i++) {
      if (foods[i].active) {
        float d = hypot(foods[i].x - (customFishes[c].x + 16), foods[i].y - (customFishes[c].y + 12));
        if (d < minDist) { minDist = d; target = i; }
      }
    }
    if (target != -1) {
      float dx = foods[target].x - (customFishes[c].x + 16);
      float dy = foods[target].y - (customFishes[c].y + 12);
      if (minDist < 16) {
        foods[target].active = false;
        spawnStars(customFishes[c].x + 16, customFishes[c].y + 12);
      } else {
        customFishes[c].vx = (dx / minDist) * 3.2;
        customFishes[c].vy = (dy / minDist) * 3.2;
      }
    } else {
      if (customFishes[c].x < 10 || customFishes[c].x > 198) customFishes[c].vx = -customFishes[c].vx;
      if (customFishes[c].y < 25 || customFishes[c].y > 180) customFishes[c].vy = -customFishes[c].vy;
      if (abs(customFishes[c].vx) > 1.8) customFishes[c].vx *= 0.92;
      if (abs(customFishes[c].vy) > 0.8) customFishes[c].vy *= 0.92;
    }
    customFishes[c].x += customFishes[c].vx;
    customFishes[c].y += customFishes[c].vy;
  }

  for (int i = 0; i < 12; i++) {
    if (foods[i].active) {
      foods[i].y += 1.1;
      if (foods[i].y > 230) foods[i].active = false;
    }
  }

  for (int i = 0; i < 24; i++) {
    if (stars[i].life > 0) {
      stars[i].y += stars[i].vy;
      stars[i].life--;
    }
  }

  renderFrame();
  delay(15);
}
