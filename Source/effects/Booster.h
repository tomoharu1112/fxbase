#pragma once
#include <cmath>
#include "../Effect.h"

class Booster : public Effect
{
public:
    void prepare (float sampleRate) override
    {
        fs = sampleRate;
        inputLpState = toneLpState = 0.0f;
    }

protected:
    float process (float x) override
    {
        // 低音を削る
        inputLpState += coeff (100.0f) * (x - inputLpState);
        float y = x - inputLpState;

        // ブースター → クリッパー
        y = std::pow (10.0f, knob (gain) / 20.0f) * y;
        y = (y * y > 1.0f) ? ((y > 0) ? 1.0f : -1.0f) : y;

        // TONE と LEVEL
        toneLpState += coeff (knob (tone)) * (y - toneLpState);
        return std::pow (10.0f, knob (level) / 20.0f) * toneLpState;
    }

private:
    float coeff (float fc) const { return 1.0f - std::exp (-6.2831853f * fc / fs); }

    int gain  = addKnob ("Gain (dB)",  0.0f, 40.0f, 12.0f);
    int tone  = addKnob ("Tone (Hz)",  800.0f, 8000.0f, 4000.0f);
    int level = addKnob ("Level (dB)", -40.0f, 0.0f, -18.0f);

    float fs = 48000.0f;
    float inputLpState = 0.0f, toneLpState = 0.0f;
};
