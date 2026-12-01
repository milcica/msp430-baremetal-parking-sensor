/**
 * @file function.h
 * @brief Declaration of function used to determine
 * the blinking frequency of a diode based on distance
 */

#ifndef FUNCTION_H_
#define FUNCTION_H_

/**
 * @brief Function used to determine the blinking frequency
 * @param calculated distance between the sensor and the object in cm
 * The range of distances of interest is separated into segments
 * Each segment is assigned a small range of frequencies, so that the change
 * corresponds to exponential characteristic
 * The changes in frequencies are linear in specific segments for better interpolation
 */
extern float calculateFrequency(float distance);

#endif /* FUNCTION_H_ */
