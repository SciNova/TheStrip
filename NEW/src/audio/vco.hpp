#ifndef VCO_HPP
#define VCO_HPP

constexpr float FREQUENCY_RANGE = 1.0f;

enum class WaveformType {
	NONE = 0,
	SINUS,
	SQUARE,
	SAWTOOTH,
	NOISE,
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
};

#endif
