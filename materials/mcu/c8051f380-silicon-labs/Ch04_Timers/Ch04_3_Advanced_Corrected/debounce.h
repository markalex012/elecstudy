#ifndef DEBOUNCE_H
#define DEBOUNCE_H
/* Call once each ms; state=1 means debounced RELEASED.
 * Need 20 consecutive samples different from the current stable state.
 * event is a one-tick pulse on a stable press only. */
#define DEBOUNCE(raw, state, age, event) do {     (event) = 0;     if ((raw) == (state)) { (age) = 0; }     else if (++(age) >= 20U) {         (state) = (raw); (age) = 0;         if ((state) == 0) (event) = 1;     } } while (0)
#endif
