/**
 * @file function.c
 * @brief Implementation of function used to determine LED blinking frequency (discrete version)
 */

#include <msp430.h>
#include "function.h"

// Define constants for distance thresholds (in cm)
#define DIST_SAFE_MAX       150
#define DIST_CAUTION_MAX    100
#define DIST_WARNING_MAX    50
#define DIST_DANGER_MAX     20
#define DIST_CRITICAL_MAX   10

// Define discrete frequencies (in Hz)
#define FREQ_SAFE           0.25   // Far away
#define FREQ_CAUTION        0.5    // Getting closer
#define FREQ_WARNING        1.5    // Medium distance
#define FREQ_DANGER         3.0    // Close
#define FREQ_CRITICAL       5.0    // Very close
#define FREQ_EMERGENCY      10.0   // Almost touching

float calculateFrequency(float distance)
{
    if (distance > DIST_SAFE_MAX) {
        return FREQ_SAFE;       // Very far � slow blink
    }
    else if (distance > DIST_CAUTION_MAX) {
        return FREQ_CAUTION;    // Moderately far
    }
    else if (distance > DIST_WARNING_MAX) {
        return FREQ_WARNING;    // Medium range
    }
    else if (distance > DIST_DANGER_MAX) {
        return FREQ_DANGER;     // Getting close
    }
    else if (distance > DIST_CRITICAL_MAX) {
        return FREQ_CRITICAL;   // Very close
    }
    else {
        return FREQ_EMERGENCY;  // Too close � max frequency
    }
}
