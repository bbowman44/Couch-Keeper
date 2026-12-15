#pragma once

#include <vector>
#include <cstdint>

namespace speaker {
void i2s_speaker_tx_init();
void i2s_speaker_write(void *args);

enum class Tone_Duration {
    TwoSeconds,
    FiveSeconds
};

void wavetable_generation(Tone_Duration Duration, int buff_size, std::vector<std::int16_t>& w_buff);

}