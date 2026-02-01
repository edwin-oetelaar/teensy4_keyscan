/*
    Main application entry point
*/
#include "key_scanner.h"
#include "status_led.h"
#include <Arduino.h>

// Context object voor de applicatie
typedef struct {
        key_scanner_t *scanner;
        uint32_t last_keys_state;
        unsigned long last_poll_time; // voor polling interval keyscan
        // blinky
        status_led_t *sys_led;
        uint32_t last_tick; // voor non-blocking blink
} app_context_t;

app_context_t *ctx = NULL;

void setup() {
        // Initialiseer Serial voor debug output
        Serial.begin(115200);
        // Wacht kort op Serial connectie (alleen nodig als u direct na boot
        // output wilt zien)
        while (!Serial && millis() < 2000)
                ;

        Serial.println("Start Key Scanner System...");

        ctx = (app_context_t *)malloc(sizeof(app_context_t));
        if (ctx) {
                ctx->scanner = key_scanner_new();
                ctx->last_keys_state = 0;
                ctx->last_poll_time = 0;

                // Teensy 4.0 onboard LED is pin 13
                ctx->sys_led = status_led_new(13);
                ctx->last_tick = millis();
        }
}

void loop() {
        if (!ctx || !ctx->scanner)
                return;

        unsigned long current_time = millis();

        // Poll interval van 10ms (gelijk aan Python example)
        if (current_time - ctx->last_poll_time >= 10) {

                uint32_t current_keys = key_scanner_scan(ctx->scanner);

                if (current_keys != ctx->last_keys_state) {
                        // Buffer alloceren op de stack
                        char msg_buffer[128];

                        // C-functie aanroepen om buffer te vullen
                        key_scanner_get_state_str(current_keys, msg_buffer,
                                                  sizeof(msg_buffer));

                        // Output via C++ Serial object
                        Serial.print("Status gewijzigd: ");
                        Serial.println(msg_buffer);

                        ctx->last_keys_state = current_keys;
                }

                ctx->last_poll_time = current_time;
        }

        // Non-blocking blink
        if (current_time - ctx->last_tick >= 500) {
                status_led_toggle(ctx->sys_led);
                ctx->last_tick = current_time;
        }
}