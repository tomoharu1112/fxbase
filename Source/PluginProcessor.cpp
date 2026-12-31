// DAWやスタンドアロンアプリとエフェクトをつなぐ部分
#include <juce_audio_processors/juce_audio_processors.h>
#include "CurrentEffect.h"

class FxProcessor : public juce::AudioProcessor
{
public:
    FxProcessor()
        : AudioProcessor (BusesProperties()
              .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
              .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
          params (*this, nullptr, "params", createLayout (fx))
    {
        effectOn = params.getRawParameterValue ("on");
        for (int i = 0; i < (int) fx.getKnobs().size(); ++i)
            knobValues.push_back (params.getRawParameterValue (knobId (i)));
    }

    void prepareToPlay (double sampleRate, int) override
    {
        fx.prepare ((float) sampleRate);
    }

    void releaseResources() override {}

    bool isBusesLayoutSupported (const BusesLayout& layout) const override
    {
        const auto in  = layout.getMainInputChannelSet();
        const auto out = layout.getMainOutputChannelSet();
        const auto mono = juce::AudioChannelSet::mono();
        const auto stereo = juce::AudioChannelSet::stereo();
        return (in == mono || in == stereo) && (out == mono || out == stereo);
    }

    // オーディオのブロックが届くたびに呼ばれる。ここではメモリ確保などをしない。
    void processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override
    {
        juce::ScopedNoDenormals noDenormals;

        // 画面のつまみの値をエフェクトに渡す
        fx.setEnabled (effectOn->load() > 0.5f);
        for (int i = 0; i < (int) knobValues.size(); ++i)
            fx.setKnob (i, knobValues[(size_t) i]->load());

        // IXO12のギター端子は入力2。入力が2chあれば2ch目、1chなら1ch目を使う
        const int guitarCh = getTotalNumInputChannels() > 1 ? 1 : 0;
        const float* guitar = buffer.getReadPointer (guitarCh);
        float* out = buffer.getWritePointer (0);

        for (int i = 0; i < buffer.getNumSamples(); ++i)
            out[i] = fx.processSample (guitar[i]);

        for (int ch = 1; ch < buffer.getNumChannels(); ++ch)
            buffer.copyFrom (ch, 0, buffer, 0, 0, buffer.getNumSamples());
    }

    juce::AudioProcessorEditor* createEditor() override { return new juce::GenericAudioProcessorEditor (*this); }
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& data) override
    {
        if (auto xml = params.copyState().createXml())
            copyXmlToBinary (*xml, data);
    }

    void setStateInformation (const void* data, int size) override
    {
        if (auto xml = getXmlFromBinary (data, size))
            params.replaceState (juce::ValueTree::fromXml (*xml));
    }

private:
    static juce::String knobId (int i) { return "knob" + juce::String (i); }

    // エフェクトが持つつまみの一覧から、画面のつまみを自動で作る
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout (const Effect& effect)
    {
        juce::AudioProcessorValueTreeState::ParameterLayout layout;
        layout.add (std::make_unique<juce::AudioParameterBool> (juce::ParameterID { "on", 1 }, "Effect On", true));

        int i = 0;
        for (const auto& k : effect.getKnobs())
            layout.add (std::make_unique<juce::AudioParameterFloat> (
                juce::ParameterID { knobId (i++), 1 }, k.name, k.min, k.max, k.value));

        return layout;
    }

    CurrentEffect fx; // params より先に書く（先に作られる必要がある）
    juce::AudioProcessorValueTreeState params;
    std::atomic<float>* effectOn = nullptr;
    std::vector<std::atomic<float>*> knobValues;
};

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new FxProcessor(); }
