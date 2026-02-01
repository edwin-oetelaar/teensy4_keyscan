#ifndef KEY_SCANNER_H
#define KEY_SCANNER_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h> // Voor size_t

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _key_scanner_t key_scanner_t;

key_scanner_t *key_scanner_new(void);
void key_scanner_destroy(key_scanner_t **self_p);

uint32_t key_scanner_scan(key_scanner_t *self);

/* 
   Nieuwe functie: Vertaalt de bits naar een leesbare string in een buffer.
   buffer: pointer naar char array
   maxlen: grootte van de buffer
   state: de bitmap om te vertalen
*/
void key_scanner_get_state_str(uint32_t state, char *buffer, size_t maxlen);

#ifdef __cplusplus
}
#endif

#endif