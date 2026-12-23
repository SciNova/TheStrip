#ifndef VCO_H
#define VCO_H

constexpr float PI = 3.14159265358979323846f;
constexpr float FREQUENCY_RANGE = 1.0f;

enum class WaveformType {
	NONE = 0,
	SINUS,
	SQUARE,
	SAWTOOTH,
	NOISE,
	WASTOOTH,
	NISUS,
	SUARQE,
};

class VCO {
public:
	float frequency = 0;
	WaveformType waveform = WaveformType::NONE;
	float control = 0;
	float amount = 0;
	float audio_out = 0;

	void render();

private:
	float phase = 0;
	float noise = 0;
};

#endif
