/*
 * config.h
 */

#ifndef CONFIG_H_
#define CONFIG_H_


#define INITIAL_TIMER_PERIOD      (4096) // period after which LEDs are toggled
                                    // initial period corresponds to 1 Hz

#define MEASUREMENT_PERIOD        (73400)  // ~70ms

#define IMPULSE_DURATION          (11)   // ~11us (10.49us)

#define SAMPLING_WINDOW           (64)    // number of samples before processing starts

#define BR9600                    (109)

#define BRS9600                   (UCBRS_2)

#endif /* CONFIG_H_ */
