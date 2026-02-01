/*
    Status LED klasse - Private Implementation
*/

#include "status_led.h"
#include <Arduino.h> // Gebruik Arduino enkel als HAL
#include <stdlib.h>

// Private structure definitie
struct _status_led_t {
        uint8_t pin;
        bool state;
};

status_led_t *status_led_new(uint8_t pin_number) {
        status_led_t *self = (status_led_t *)malloc(sizeof(status_led_t));
        if (!self)
                return NULL;

        self->pin = pin_number;
        self->state = false;

        // Hardware setup
        pinMode(self->pin, OUTPUT);
        digitalWrite(self->pin, LOW);

        return self;
}

void status_led_destroy(status_led_t **self_p) {
        if (!self_p)
                return;
        status_led_t *self = *self_p;
        if (self) {
                // Safe state bij afsluiten
                digitalWrite(self->pin, LOW);
                pinMode(self->pin, INPUT);
                free(self);
                *self_p = NULL;
        }
}

void status_led_set(status_led_t *self, bool active) {
        if (!self)
                return;
        self->state = active;
        digitalWrite(self->pin, self->state ? HIGH : LOW);
}

void status_led_toggle(status_led_t *self) {
        if (!self)
                return;
        status_led_set(self, !self->state);
}

bool status_led_is_active(status_led_t *self) {
        if (!self)
                return false;
        return self->state;
}