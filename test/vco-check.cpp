#include <math.h>
#include <stdint.h>
#include <stdio.h>

#include "../kernal/kernal.h"
// the tests look at the private state too
#define private public
#include "../kernal/vco.h"
#undef private

uint32_t GETTIME() {
	return 0;
}

float RANDOM() {
	return 0;
}

#define TWO_PI_D 6.283185307179586
#define DURATION 1.0
#define STEP_HZ 0.1
#define MIN_HZ 20.0
#define MAX_HZ 20000.0

static double wrapped_diff(double a, double b) {
	double d = fabs(a - b);
	if (d > M_PI)
		d = TWO_PI_D - d;
	return d;
}

int main() {
	uint64_t n_samples = (uint64_t)(DURATION * SAMPLERATE);
	long n_steps = (long)((MAX_HZ - MIN_HZ) / STEP_HZ);
	double worst_cents = 0;
	double worst_hz_error = 0;
	double worst_freq = 0;
	for (long i = 0; i <= n_steps; i++) {
		double freq = MIN_HZ + i * STEP_HZ;
		VCO vco;
		vco.frequency = (float)freq;
		for (uint64_t s = 0; s < n_samples; s++)
			vco.render();
		double true_total_cycles = freq * DURATION;
		double true_cycles = fmod(true_total_cycles, 1.0);
		double true_phase = true_cycles * TWO_PI_D;
		double err_rad = wrapped_diff((double)vco.phase, true_phase);
		double err_cycles = err_rad / TWO_PI_D;
		double hz_error = err_cycles / DURATION;
		double cents = 1200.0 * log2(1.0 + err_cycles / true_total_cycles);
		if (cents > worst_cents) {
			worst_cents = cents;
			worst_hz_error = hz_error;
			worst_freq = freq;
		}
	}
	printf("%.6fHz (%.4f cents) at %.1fHz\n", worst_hz_error, worst_cents, worst_freq);
	return 0;
}
