#ifndef VCA_HPP
#define VCA_HPP

constexpr float VOLUME_RANGE = 1.0f;

class VCA {
public:
	float audio_in = 0;
	float control = 0;
	float amount = 0;
	float audio_out = 0;

	void render();
};

#endif
