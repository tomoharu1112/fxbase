#pragma once
#include <cstddef>
#include <vector>

struct Knob
{
    const char* name; // 画面に出る名前（英数字）
    float min, max;   // 範囲
    float value;      // 今の値
};

class Effect
{
public:
    virtual ~Effect() = default;

    // バッファ確保・初期化
    virtual void prepare (float sampleRate) = 0;

    void setEnabled (bool e) { enabled = e; }
    float processSample (float x) { return enabled ? process (x) : x; }

    const std::vector<Knob>& getKnobs() const { return knobs; }
    void setKnob (int index, float v) { knobs[(size_t) index].value = v; }

protected:
    // 音の処理(1サンプル)
    virtual float process (float x) = 0;

    // ノブ追加,その番号を受け取る
    int addKnob (const char* name, float min, float max, float initial)
    {
        knobs.push_back ({ name, min, max, initial });
        return (int) knobs.size() - 1;
    }

    float knob (int index) const { return knobs[(size_t) index].value; }

private:
    bool enabled = true;
    std::vector<Knob> knobs;
};
