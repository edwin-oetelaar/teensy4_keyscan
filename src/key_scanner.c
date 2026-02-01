#include "key_scanner.h"
#include <Arduino.h>
#include <stdlib.h>
#include <stdio.h>  // Voor snprintf
#include <string.h> // Voor strncat

#define NUM_ROWS 8
#define NUM_COLS 4
#define SETTLE_US 50 

static const uint8_t ROW_PINS[NUM_ROWS] = {24, 25, 26, 27, 28, 29, 30, 31}; 
static const uint8_t COL_PINS[NUM_COLS] = {6, 9, 15, 16};                   

struct _key_scanner_t {
    uint32_t last_state;
};

key_scanner_t *
key_scanner_new(void) {
    key_scanner_t *self = (key_scanner_t *)malloc(sizeof(key_scanner_t));
    if (!self) return NULL;
    self->last_state = 0;

    for (int i = 0; i < NUM_ROWS; i++) {
        pinMode(ROW_PINS[i], OUTPUT);
        digitalWrite(ROW_PINS[i], LOW);
    }
    for (int i = 0; i < NUM_COLS; i++) {
        pinMode(COL_PINS[i], INPUT_PULLDOWN);
    }
    return self;
}

void 
key_scanner_destroy(key_scanner_t **self_p) {
    if (!self_p) return;
    key_scanner_t *self = *self_p;
    if (self) {
        for (int i = 0; i < NUM_ROWS; i++) pinMode(ROW_PINS[i], INPUT);
        free(self);
        *self_p = NULL;
    }
}

uint32_t 
key_scanner_scan(key_scanner_t *self) {
    if (!self) return 0;
    uint32_t current_state = 0;

    for (int r = 0; r < NUM_ROWS; r++) {
        digitalWrite(ROW_PINS[r], HIGH);
        delayMicroseconds(SETTLE_US);

        for (int c = 0; c < NUM_COLS; c++) {
            if (digitalRead(COL_PINS[c]) == HIGH) {
                int bit_index = (r * NUM_COLS) + c;
                current_state |= (1UL << bit_index);
            }
        }
        digitalWrite(ROW_PINS[r], LOW);
    }
    self->last_state = current_state;
    return current_state;
}

// Pure C string formatter
void 
key_scanner_get_state_str(uint32_t state, char *buffer, size_t maxlen) {
    if (maxlen == 0) return;
    buffer[0] = '\0'; // Start met lege string

    if (state == 0) {
        snprintf(buffer, maxlen, "Geen toetsen.");
        return;
    }

    // Bouw de string op
    char temp[32];
    for (int r = 0; r < NUM_ROWS; r++) {
        for (int c = 0; c < NUM_COLS; c++) {
            int bit_index = (r * NUM_COLS) + c;
            
            if (state & (1UL << bit_index)) {
                snprintf(temp, sizeof(temp), "[T%d,MK%d] ", r, c + 1);
                
                // Veilig samenvoegen: controleer of er nog ruimte is
                if (strlen(buffer) + strlen(temp) < maxlen - 1) {
                    strncat(buffer, temp, maxlen - strlen(buffer) - 1);
                }
            }
        }
    }
}