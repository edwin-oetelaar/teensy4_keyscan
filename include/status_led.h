/*
    Status LED klasse - Public Interface
    Volgt Scalable C conventies.
*/

#ifndef STATUS_LED_H
#define STATUS_LED_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Opaque structure reference
typedef struct _status_led_t status_led_t;

// Constructor: Initialiseert de hardware pin
status_led_t *status_led_new(uint8_t pin_number);

// Destructor: Geeft resources vrij (indien van toepassing) en reset pin
void status_led_destroy(status_led_t **self_p);

// Methods
void status_led_set(status_led_t *self, bool active);
void status_led_toggle(status_led_t *self);
bool status_led_is_active(status_led_t *self);

#ifdef __cplusplus
}
#endif

#endif