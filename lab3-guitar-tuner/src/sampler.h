#ifndef SAMPLER_H_
#define SAMPLER_H_

/**
 * Starts sampling the microphone (GPIO32) with a given frequency.
 * Parameter freq: the sampling frequency
 */
void startSampling(int freq);

/**
 * Stops the sampling process.
 */
void stopSampling();

/**
 * Resets frequency detection without stopping the sampling process.
 */
void resetSampling();

/**
 * Computes the average frequency of the signal that has been (or is being) sampled.
 */
float getFrequency();

#endif
