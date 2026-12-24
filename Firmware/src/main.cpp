#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <Adafruit_NeoPixel.h>

// --- ZERO-DECK Mainframe Pinout (matches docs/pin_and_power.md) ---
static constexpr uint8_t PIN_JOY_L_X   = 1;   // ADC1_CH0
static constexpr uint8_t PIN_JOY_L_Y   = 2;   // ADC1_CH1
static constexpr uint8_t PIN_EXP_INT   = 3;   // TCA9555 open-drain INT# (10k PU; INPUT only)
static constexpr uint8_t PIN_JOY_R_X   = 4;   // ADC1_CH3
static constexpr uint8_t PIN_JOY_R_Y   = 5;   // ADC1_CH4
static constexpr uint8_t PIN_I2C_SDA   = 8;
static constexpr uint8_t PIN_I2C_SCL   = 9;
static constexpr uint8_t PIN_LCD_CS    = 10;
static constexpr uint8_t PIN_SPI_MOSI  = 11;
static constexpr uint8_t PIN_SPI_SCK   = 12;
static constexpr uint8_t PIN_SPI_MISO  = 13;
static constexpr uint8_t PIN_LCD_DC    = 14;
static constexpr uint8_t PIN_CART_AUX  = 21;
static constexpr uint8_t PIN_RGB_DATA  = 38;
static constexpr uint8_t PIN_CART_TX   = 41;
static constexpr uint8_t PIN_LCD_BL    = 43;  // LEDC PWM
static constexpr uint8_t PIN_CART_CS_A = 47;
static constexpr uint8_t PIN_CART_CS_B = 48;

static constexpr uint8_t NUM_LEDS      = 10;
static constexpr uint8_t I2C_TCA9555   = 0x20;
static constexpr uint8_t I2C_EEPROM    = 0x50;

// TCA9555 registers
static constexpr uint8_t TCA_IN0       = 0x00;
static constexpr uint8_t TCA_OUT1      = 0x03;
static constexpr uint8_t TCA_CFG0      = 0x06;
static constexpr uint8_t TCA_CFG1      = 0x07;

// TCA9555 Port 1 bits (P1.0..P1.7)
static constexpr uint8_t P1_JOY_L_SW   = (1 << 0);
static constexpr uint8_t P1_JOY_R_SW   = (1 << 1);
static constexpr uint8_t P1_ENC_SW     = (1 << 2);
static constexpr uint8_t P1_ENC_A      = (1 << 3);
static constexpr uint8_t P1_ENC_B      = (1 << 4);
static constexpr uint8_t P1_CART_PRES  = (1 << 5);  // Active-low (0 = seated)
static constexpr uint8_t P1_CART_PWR   = (1 << 6);  // TPS22918 EN (active-high)
static constexpr uint8_t P1_LCD_RST    = (1 << 7);  // Active-low ST7789 RST

// RGB565 Palette (Black / Crimson / Gold)
static constexpr uint16_t C_BLACK      = 0x0000;
static constexpr uint16_t C_CRIMSON    = 0xD825;  // #D90429 RGB565
static constexpr uint16_t C_GOLD       = 0xD566;  // ~#D4AF37
static constexpr uint16_t C_DIM        = 0x4208;

Adafruit_ST7789 tft(&SPI, PIN_LCD_CS, PIN_LCD_DC, -1);
Adafruit_NeoPixel strip(NUM_LEDS, PIN_RGB_DATA, NEO_GRB + NEO_KHZ800);

static uint8_t tcaOut1 = P1_LCD_RST;  // CART_PWR_EN LOW @ boot
static uint8_t lastEncAB = 0;
static int32_t encCount = 0;
static bool cartPowered = false;

static void tcaWrite(uint8_t reg, uint8_t val) {
    Wire.beginTransmission(I2C_TCA9555);
    Wire.write(reg);
    Wire.write(val);
    Wire.endTransmission();
}

static uint16_t tcaRead16() {
    Wire.beginTransmission(I2C_TCA9555);
    Wire.write(TCA_IN0);
    if (Wire.endTransmission(false) != 0) return 0xFFFF;
    if (Wire.requestFrom(I2C_TCA9555, (uint8_t)2) != 2) return 0xFFFF;
    uint8_t lo = Wire.read();
    uint8_t hi = Wire.read();
    return ((uint16_t)hi << 8) | lo;
}

static uint8_t crc8Smbus(const uint8_t* data, size_t len) {
    uint8_t crc = 0x00;
    for (size_t i = 0; i < len; ++i) {
        crc ^= data[i];
        for (uint8_t b = 0; b < 8; ++b) {
            crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0x07) : (uint8_t)(crc << 1);
        }
    }
    return crc;
}

static bool readEeprom256(uint8_t* buf) {
    // Read AT24C02 in 32-byte chunks to stay inside Arduino Wire RX buffer
    for (uint16_t off = 0; off < 256; off += 32) {
        Wire.beginTransmission(I2C_EEPROM);
        Wire.write((uint8_t)off);
        if (Wire.endTransmission(false) != 0) return false;
        if (Wire.requestFrom(I2C_EEPROM, (uint8_t)32) != 32) return false;
        for (uint8_t i = 0; i < 32; ++i) buf[off + i] = Wire.read();
    }
    return true;
}

static void setCartPinsHiZ(bool hiZ) {
    if (hiZ) {
        pinMode(PIN_CART_CS_A, INPUT);
        pinMode(PIN_CART_CS_B, INPUT);
        pinMode(PIN_CART_TX,   INPUT);
        pinMode(PIN_CART_AUX,  INPUT);
    } else {
        digitalWrite(PIN_CART_CS_A, HIGH);
        digitalWrite(PIN_CART_CS_B, HIGH);
        digitalWrite(PIN_CART_TX,   HIGH);
        pinMode(PIN_CART_CS_A, OUTPUT);
        pinMode(PIN_CART_CS_B, OUTPUT);
        pinMode(PIN_CART_TX,   OUTPUT);
        pinMode(PIN_CART_AUX,  INPUT);  // Default safe input (e.g. SX1262 BUSY)
    }
}

static uint32_t cartEdgeMs = 0;
static bool lastCartRaw = false;

static void probeCartridge(bool seatedRaw, uint32_t nowMs) {
    if (seatedRaw != lastCartRaw) {
        lastCartRaw = seatedRaw;
        cartEdgeMs = nowMs;
    }
    if (nowMs - cartEdgeMs < 50) return;

    if (!seatedRaw) {
        if (cartPowered) {
            setCartPinsHiZ(true);
            tcaOut1 &= (uint8_t)~P1_CART_PWR;
            tcaWrite(TCA_OUT1, tcaOut1);
            cartPowered = false;
            Serial.println("[CART] Unplugged -> pins Hi-Z, TPS22918 rail OFF");
        }
        return;
    }
    if (cartPowered) return;

    // Enable TPS22918 load switches (3V3_SW + 5V_SW) & wait soft-start before driving bus
    tcaOut1 |= P1_CART_PWR;
    tcaWrite(TCA_OUT1, tcaOut1);
    cartPowered = true;
    delay(15);
    setCartPinsHiZ(false);

    uint8_t buf[256] = {0};
    if (!readEeprom256(buf)) {
        Serial.println("[CART] Present, but no AT24C02 ACK @ 0x50");
        return;
    }
    if (memcmp(buf, "ZERO", 4) != 0) {
        Serial.println("[CART] AT24C02 @ 0x50 blank/bad magic");
        return;
    }
    if (buf[0x04] != 0x01) {
        Serial.printf("[CART] Unsupported spec_ver=0x%02X\n", buf[0x04]);
        return;
    }
    uint8_t calc = crc8Smbus(buf, 255);
    if (calc != buf[255]) {
        Serial.printf("[CART] CRC8 FAIL calc=0x%02X got=0x%02X\n", calc, buf[255]);
        return;
    }

    uint8_t  hwRev   = buf[0x05];
    uint8_t  modId   = buf[0x06];
    uint8_t  busFlg  = buf[0x07];
    uint16_t max3v3  = (uint16_t)buf[0x08] | ((uint16_t)buf[0x09] << 8);
    uint16_t max5v   = (uint16_t)buf[0x0A] | ((uint16_t)buf[0x0B] << 8);
    uint32_t caps    = (uint32_t)buf[0x0C] | ((uint32_t)buf[0x0D] << 8) |
                       ((uint32_t)buf[0x0E] << 16) | ((uint32_t)buf[0x0F] << 24);
    char name[21]    = {0};
    memcpy(name, &buf[0x14], 20);

    Serial.printf("[CART] OK ID=0x%02X REV=0x%02X NAME=\"%s\" 3V3=%umA 5V=%umA FLAGS=0x%02X CAPS=0x%08lX\n",
                  modId, hwRev, name, max3v3, max5v, busFlg, (unsigned long)caps);
}

static void drawZeroSplash() {
    tft.fillScreen(C_BLACK);
    // Outer gold HUD frame
    tft.drawRect(4, 4, 312, 232, C_GOLD);
    tft.drawRect(7, 7, 306, 226, C_DIM);

    // Stylized Geass-inspired angular crest (vector primitives)
    int16_t cx = 160, cy = 88;
    tft.drawLine(cx, cy + 28, cx - 58, cy - 18, C_CRIMSON);
    tft.drawLine(cx, cy + 28, cx + 58, cy - 18, C_CRIMSON);
    tft.drawLine(cx, cy + 20, cx - 42, cy - 14, C_CRIMSON);
    tft.drawLine(cx, cy + 20, cx + 42, cy - 14, C_CRIMSON);
    tft.drawTriangle(cx, cy - 26, cx - 22, cy - 6, cx + 22, cy - 6, C_GOLD);
    tft.fillTriangle(cx, cy - 4, cx - 12, cy + 12, cx + 12, cy + 12, C_CRIMSON);

    // Title & telemetry footer
    tft.setTextColor(C_GOLD);
    tft.setTextSize(3);
    tft.setCursor(79, 138);
    tft.print("ZERO-DECK");

    tft.drawFastHLine(48, 170, 224, C_CRIMSON);
    tft.setTextColor(C_CRIMSON);
    tft.setTextSize(1);
    tft.setCursor(79, 182);
    tft.print("MODULAR ROBOTICS CONTROLLER");
    tft.setTextColor(C_GOLD);
    tft.setCursor(100, 202);
    tft.print("SYSTEM BOOT // READY");
}

static void pulseCrimson(uint32_t nowMs) {
    // Triangle wave 0..255 (~2 s period), capped brightness for 5V budget
    uint32_t phase = nowMs % 2000;
    uint8_t level = (phase < 1000) ? (uint8_t)(phase * 255 / 1000)
                                   : (uint8_t)((2000 - phase) * 255 / 1000);
    uint8_t r = (uint8_t)((uint16_t)0xD9 * level / 255);
    uint8_t g = (uint8_t)((uint16_t)0x04 * level / 255);
    uint8_t b = (uint8_t)((uint16_t)0x29 * level / 255);
    uint32_t c = strip.Color(r, g, b);
    for (uint8_t i = 0; i < NUM_LEDS; ++i) strip.setPixelColor(i, c);
    strip.show();
}

static void updateEncoder(uint8_t ab) {
    static constexpr int8_t QUAD_LUT[16] = {
        0, -1,  1,  0,
        1,  0,  0, -1,
       -1,  0,  0,  1,
        0,  1, -1,  0
    };
    uint8_t idx = (uint8_t)((lastEncAB << 2) | (ab & 0x03));
    encCount += QUAD_LUT[idx];
    lastEncAB = ab & 0x03;
}

void setup() {
    Serial.begin(115200);
    delay(250);
    Serial.println("\n=== ZERO-DECK HW BRINGUP ===");

    analogReadResolution(12);
    pinMode(PIN_EXP_INT, INPUT);
    setCartPinsHiZ(true);  // Keep cart lines Hi-Z while 3V3_SW is OFF
    pinMode(PIN_LCD_BL, OUTPUT);
    digitalWrite(PIN_LCD_BL, LOW);

    // I2C0 + TCA9555 init (P1.6 CART_PWR_EN & P1.7 LCD_RST as outputs)
    Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL, 400000);
    tcaWrite(TCA_CFG0, 0xFF);
    tcaWrite(TCA_CFG1, (uint8_t)~(P1_CART_PWR | P1_LCD_RST));
    // Pulse ST7789 hardware reset via TCA9555 P1.7
    tcaOut1 = 0x00;
    tcaWrite(TCA_OUT1, tcaOut1);
    delay(15);
    tcaOut1 = P1_LCD_RST;
    tcaWrite(TCA_OUT1, tcaOut1);
    delay(120);

    // ST7789 SPI2 init & Zero HUD splash
    SPI.begin(PIN_SPI_SCK, PIN_SPI_MISO, PIN_SPI_MOSI, PIN_LCD_CS);
    tft.init(240, 320);
    tft.setRotation(1);
    drawZeroSplash();
    digitalWrite(PIN_LCD_BL, HIGH);

    // SK6812 MINI-E RGB chain (capped ~35% for safe USB bring-up)
    strip.begin();
    strip.setBrightness(90);
    strip.show();

    // Seed encoder state & probe cartridge (if seated at boot)
    uint16_t exp = tcaRead16();
    lastEncAB = (uint8_t)((exp >> 11) & 0x03);
    lastCartRaw = ((exp >> 8) & P1_CART_PRES) == 0;
    cartEdgeMs = millis() - 60;
    probeCartridge(lastCartRaw, millis());
}

void loop() {
    static uint32_t lastLedMs = 0;
    static uint32_t lastTcaMs = 0;
    static uint32_t lastLogMs = 0;
    static uint16_t exp = 0xFFFF;
    uint32_t now = millis();

    if (now - lastLedMs >= 20) {
        lastLedMs = now;
        pulseCrimson(now);
    }

    if (digitalRead(PIN_EXP_INT) == LOW || (now - lastTcaMs >= 5)) {
        lastTcaMs = now;
        uint16_t rd = tcaRead16();
        if (rd != 0xFFFF) {
            exp = rd;
            uint8_t hi = (uint8_t)(exp >> 8);
            updateEncoder((hi >> 3) & 0x03);  // P1.3=A, P1.4=B
            probeCartridge((hi & P1_CART_PRES) == 0, now);
        }
    }

    if (now - lastLogMs >= 250) {
        lastLogMs = now;
        int lx = analogRead(PIN_JOY_L_X);
        int ly = analogRead(PIN_JOY_L_Y);
        int rx = analogRead(PIN_JOY_R_X);
        int ry = analogRead(PIN_JOY_R_Y);
        uint8_t keys = (uint8_t)(~(exp & 0xFF) & 0xFF);  // KEY1..6 + PADDLE_L/R
        uint8_t btn  = (uint8_t)((~((exp >> 8) & 0xFF)) & (P1_JOY_L_SW | P1_JOY_R_SW | P1_ENC_SW));
        Serial.printf("ADC L(%4d,%4d) R(%4d,%4d) K/P=0x%02X SW=0x%02X ENC=%ld\n",
                      lx, ly, rx, ry, keys, btn, (long)encCount);
    }
}
