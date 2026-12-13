/* clamp.h - the "header" for clamp.c.
 *
 * In C, a header file lists what a .c file offers to other files
 * (here, one function), without the code itself. Any file that wants
 * to use clamp() writes #include "clamp.h" at the top.
 *
 * Set-up example (written with an AI assistant, see README): it exists
 * to prove the compiler and test framework work. The PID controller in
 * stage 2 will use it to keep the motor voltage inside the driver's limits.
 */

/* "Include guard": stops this file's contents being read twice if two
 * files both include it, which would be a compile error. */
#ifndef CLAMP_H
#define CLAMP_H

/* Limit x to the range [lo, hi]: below lo gives lo, above hi gives hi,
 * anything in between is returned unchanged. Assumes lo <= hi. */
double clamp(double x, double lo, double hi);

#endif /* CLAMP_H */
