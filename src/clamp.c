/* clamp.c - the code for the function declared in clamp.h.
 * Set-up example; see clamp.h for why it exists. */

#include "clamp.h"

double clamp(double x, double lo, double hi)
{
    /* Too low: return the lower limit. */
    if (x < lo) {
        return lo;
    }
    /* Too high: return the upper limit. */
    if (x > hi) {
        return hi;
    }
    /* Already inside the limits: return it unchanged. */
    return x;
}
