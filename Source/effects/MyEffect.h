#pragma once
#include "../Effect.h"

class MyEffect : public Effect
{
public:
    void prepare (float /*sampleRate*/) override {}

protected:
    float process (float x) override
    {
        return x * knob (volume);
    }

private:
    int volume = addKnob ("Volume", 0.0f, 1.0f, 0.5f);
};
