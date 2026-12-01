#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include "ST7735.h"
#include "LCD_GFX.h"
#include "ledstatus.h"
#include "mode.h"
#include "lcd.h"

#define BUTTON_PIN PB4

#define LCD_WIDTH 160
#define LCD_HEIGHT 128
#define LCD_SIZE  LCD_WIDTH * LCD_HEIGHT

#define MAIN_LEFT 2
#define MAIN_RIGHT 120
#define MAIN_TOP 20
#define MAIN_BOTTOM 126

#define MODE_LEFT 125
#define MODE_RIGHT 157
#define MODE_TOP 20
#define MODE_BOTTOM 65

#define BATTERY_LEFT 125
#define BATTERY_RIGHT 151
#define BATTERY_TOP 112
#define BATTERY_BOTTOM 123

#define BATTERY_FILL_LEFT  (BATTERY_LEFT + 1)
#define BATTERY_FILL_RIGHT (BATTERY_RIGHT - 1)
#define BATTERY_FILL_WIDTH 25

#define STATUS_DISCONNECT 0
#define STATUS_CONNECT   1

#define BATTERY_CAPACITY_MAS (1080UL * 3600UL)
#define BATTERY_ON_MA 65
#define BATTERY_OFF_MA 45

#define ECG_SAMPLE_RATE 2000

static uint32_t batteryRemaining = BATTERY_CAPACITY_MAS;
static uint16_t batteryTicks = 0;
static uint8_t lastBatteryPercent = 100;

static uint8_t currentStatus = STATUS_CONNECT;
volatile uint8_t brightness = 100;
volatile uint16_t color = WHITE;

// volatile uint8_t buzzerTicks = 0;
// volatile uint8_t buzzerFreq = 0;

static void drawTitle(void) {
    static char title[] = "HeartWare";
    LCD_drawString(3, 5, title, RED, WHITE);
}

static void drawMainBox(void) {
    LCD_drawLine(MAIN_LEFT, MAIN_TOP, MAIN_RIGHT, MAIN_TOP, BLACK);
    LCD_drawLine(MAIN_RIGHT, MAIN_TOP, MAIN_RIGHT, MAIN_BOTTOM, BLACK);
    LCD_drawLine(MAIN_RIGHT, MAIN_BOTTOM, MAIN_LEFT, MAIN_BOTTOM, BLACK);
    LCD_drawLine(MAIN_LEFT, MAIN_BOTTOM, MAIN_LEFT, MAIN_TOP, BLACK);
}

static void drawStatus(void) {
    static char status[] = "Status";
    uint16_t color;
    if (currentStatus == 1) color = GREEN; // NORMAL
    else color = RED;   // ABNORMAL
    LCD_drawString(110, 5, status, BLACK, WHITE);
    LCD_drawCircle(152, 8, 5, BLACK);
    LCD_drawSolidCircle(152, 8, 4, color);
}

uint8_t LCD_GetStatus(void) {
    return currentStatus;
}

void LCD_SetStatus(uint8_t status) {
    if (status != currentStatus) {
        currentStatus = status;
        drawStatus();
    }
}
    
uint8_t LCD_IsEnabled(void) {
    return brightness != 0;
}

void void LCD_BatterySampleTick(void) {
    batteryTicks++;

    if (batteryTicks >= ECG_SAMPLE_RATE) {
        batteryTicks = 0;

        uint8_t current =
            LCD_IsEnabled() ? BATTERY_ON_MA : BATTERY_OFF_MA;

        if (batteryRemaining >= current)
            batteryRemaining -= current;
        else
            batteryRemaining = 0;
    }
}

static uint8_t getBatteryPercent(void) {
    return (uint8_t)(
        (batteryRemaining * 100UL +
         BATTERY_CAPACITY_MAS - 1UL)
        / BATTERY_CAPACITY_MAS
    );
}

void drawMode(void) {
    LCD_drawLine(MODE_LEFT, MODE_TOP, MODE_RIGHT, MODE_TOP, BLACK);
    LCD_drawLine(MODE_RIGHT, MODE_TOP, MODE_RIGHT, MODE_BOTTOM, BLACK);
    LCD_drawLine(MODE_RIGHT, MODE_BOTTOM, MODE_LEFT, MODE_BOTTOM, BLACK);
    LCD_drawLine(MODE_LEFT, MODE_BOTTOM, MODE_LEFT, MODE_TOP, BLACK);
    static char mode[] = "MODE";
    static char qrs[] = "QRS";
    static char stat[] = "STAT";
    static char dual[] = "DUAL";
    LCD_drawString(130, 22, mode, BLACK, WHITE);
    LCD_drawLine(MODE_LEFT, MODE_TOP + 10, MODE_RIGHT, MODE_TOP + 10, BLACK);
    if (Mode_GetMode() == 0) {
        LCD_drawString(130, 54, dual, WHITE, WHITE);
        LCD_drawString(133, 34, qrs, BLACK, WHITE);
    }
    else if (Mode_GetMode() == 1) {
        LCD_drawString(133, 34, qrs, WHITE, WHITE);
        LCD_drawString(130, 44, stat, BLACK, WHITE);
    }
    else {
        LCD_drawString(130, 44, stat, WHITE, WHITE);
        LCD_drawString(130, 54, dual, BLACK, WHITE);
    }
}

static void drawBattery(void) {
    LCD_drawLine(BATTERY_LEFT, BATTERY_TOP, BATTERY_RIGHT, BATTERY_TOP, BLACK);
    LCD_drawLine(BATTERY_RIGHT, BATTERY_TOP, BATTERY_RIGHT, BATTERY_BOTTOM, BLACK);
    LCD_drawLine(BATTERY_RIGHT, BATTERY_BOTTOM, BATTERY_LEFT, BATTERY_BOTTOM, BLACK);
    LCD_drawLine(BATTERY_LEFT, BATTERY_BOTTOM, BATTERY_LEFT, BATTERY_TOP, BLACK);
    LCD_drawBlock(BATTERY_RIGHT + 2, BATTERY_TOP + 2, BATTERY_RIGHT + 4, BATTERY_TOP + 9, BLACK);
}

static void drawBatteryPercentage(uint8_t percent) {
    static char life[5];
    if (percent >= 100) percent = 100;
    life[0] = (percent >= 100) ? '1' : ' ';
    life[1] = (percent >= 10)
              ? '0' + (percent / 10) % 10 : ' ';
    life[2] = '0' + percent % 10;
    life[3] = '%';
    life[4] = '\0';
    LCD_drawString(128, 102, life, BLACK, WHITE);
}

static void fillBattery(uint8_t percent) {
    if (percent >= 100) percent = 100;
    uint8_t fillWidth = (BATTERY_FILL_WIDTH * percent) / 100;
    uint8_t fillEnd = BATTERY_FILL_LEFT + fillWidth - 1;
    
    uint16_t color = WHITE;
    if (percent > 60) color = GREEN;
    else if (percent > 20) color = YELLOW;
    else color = RED;
    
    for (uint8_t y = BATTERY_TOP + 1; y < BATTERY_BOTTOM; y++) {
        // Clear previous battery fill
        LCD_drawLine(
            BATTERY_FILL_LEFT, y,
            BATTERY_FILL_RIGHT, y,
            WHITE
        );
        
        // Draw green fill
        if (fillWidth > 0) {
            LCD_drawLine(BATTERY_FILL_LEFT, y, fillEnd, y, color);
        }
    }
}

void LCD_Init()
{
    
    lcd_init(); // from ST7735.h
  
    DDRB  &= ~(1 << BUTTON_PIN);  
    PORTB |=  (1 << BUTTON_PIN); 
    DDRD  &= ~_BV(PD0);
    PORTD &= ~_BV(PD0); 

    LCD_setScreen(WHITE);
    drawTitle();
    drawMainBox();
    drawStatus();
    drawMode();
    drawBattery();
    drawBatteryPercentage(100);
    fillBattery(100);

}

void LCD_Update(void)
{
    //LCD_Init();
    if ((PINB & (1 << BUTTON_PIN)) == 0) {
        _delay_ms(20);

        if ((PINB & (1 << BUTTON_PIN)) == 0) {
            brightness = (brightness == 100) ? 0 : 100;
            LCD_brightness(brightness);

            while ((PINB & (1 << BUTTON_PIN)) == 0) {}
            _delay_ms(20);
        }
    }

    uint8_t newStatus =
        (PIND & _BV(PD0)) ? STATUS_DISCONNECT : STATUS_CONNECT;

    if (newStatus != currentStatus) {
        currentStatus = newStatus;
        drawStatus();          // green when connected, red when disconnected
    }
        // Update battery indicator only when percentage changes
    if (LCD_IsEnabled()) {
        uint8_t percent = getBatteryPercent();

        if (percent != lastBatteryPercent) {
            drawBatteryPercentage(percent);
            fillBattery(percent);
            lastBatteryPercent = percent;
        }
    }
    LED_StatusUpdate();        // also handles the initial state
}
    