#include <Arduino.h>
#include <driver/adc.h>
#include <driver/ledc.h>

// AI-1: IR Sensor (Analog)
#define AI_IR_CH        ADC1_CHANNEL_6  // GPIO34 - IR analog sensor
#define ADC_RAW_MIN     0
#define ADC_RAW_MAX     4095

// DO-1: PWM Buzzer (Distance alarm)
#define DO_BUZZER_GPIO  26
#define LEDC_CHANNEL    0
#define BUZZER_FREQ     2000
#define BUZZER_DUTY_MAX 1023  // 10-bit

void setup() {
    Serial.begin(115200);
    delay(1000);
    
    // ADC Setup
    adc1_config_width(ADC_WIDTH_BIT_12);
    adc1_config_channel_atten(AI_IR_CH, ADC_ATTEN_DB_12);
    
    // Simple LEDC Setup (Arduino style) - for buzzer
    ledcSetup(LEDC_CHANNEL, BUZZER_FREQ, 10);
    ledcAttachPin(DO_BUZZER_GPIO, LEDC_CHANNEL);
    
    Serial.println("=== IR Sensor -> Buzzer Alarm ===");
    Serial.printf("IR Sensor: ADC1_CH%d (GPIO34)\n", AI_IR_CH);
    Serial.printf("Buzzer: GPIO%d @ %dHz\n", DO_BUZZER_GPIO, BUZZER_FREQ);
    Serial.println("Closer object = louder buzzer!");
}

void loop() {
    int raw = adc1_get_raw(AI_IR_CH);
    raw = constrain(raw, ADC_RAW_MIN, ADC_RAW_MAX);
    
    // IR sensors: closer object = lower voltage = lower ADC value
    // Invert for buzzer volume (closer = louder)
    int distance_value = ADC_RAW_MAX - raw;
    int duty = map(distance_value, 0, 4095, 0, BUZZER_DUTY_MAX);
    
    ledcWrite(LEDC_CHANNEL, duty);
    
    float distance_percent = (distance_value * 100.0) / ADC_RAW_MAX;
    Serial.printf("IR Raw:%4d -> Distance:%4d/%d (%.1f%%) -> Buzzer:%4d\n", 
                  raw, distance_value, ADC_RAW_MAX, distance_percent, duty);
    
    delay(100);
}
