#ifndef LOCAL_ITO_AUDIO_CODEC_H
#define LOCAL_ITO_AUDIO_CODEC_H

#include "audio_codec.h"

#include <esp_codec_dev.h>
#include <esp_codec_dev_defaults.h>

class LocalItoAudioCodec : public AudioCodec {
private:
    const audio_codec_data_if_t* data_if_ = nullptr;
    const audio_codec_ctrl_if_t* out_ctrl_if_ = nullptr;
    const audio_codec_if_t* out_codec_if_ = nullptr;
    const audio_codec_ctrl_if_t* in_ctrl_if_ = nullptr;
    const audio_codec_if_t* in_codec_if_ = nullptr;
    const audio_codec_gpio_if_t* gpio_if_ = nullptr;

    esp_codec_dev_handle_t output_dev_ = nullptr;
    esp_codec_dev_handle_t input_dev_ = nullptr;

    int64_t local_pending_until_us_ = 0;
    bool local_muted_ = false;
    bool local_capture_active_ = false;
    bool local_tx_paused_ = false;
    bool local_rx_running_ = false;
    bool local_amp_paused_ = false;
    bool local_audio_fault_ = false;
    void* local_i2c_bus_ = nullptr;
    uint8_t local_adc_addr_ = 0;
    gpio_num_t local_din_ = GPIO_NUM_NC;
    i2s_std_gpio_config_t local_tx_gpio_ = {};
    bool LocalOutputReady();
    bool LocalLogOutputState(const char* stage);

    void CreateDuplexChannels(gpio_num_t mclk, gpio_num_t bclk, gpio_num_t ws, gpio_num_t dout, gpio_num_t din);

    virtual int Read(int16_t* dest, int samples) override;
    virtual int Write(const int16_t* data, int samples) override;

public:
    LocalItoAudioCodec(void* i2c_master_handle, int input_sample_rate, int output_sample_rate,
        gpio_num_t mclk, gpio_num_t bclk, gpio_num_t ws, gpio_num_t dout, gpio_num_t din,
        uint8_t aw88298_addr, uint8_t es7210_addr, bool input_reference, float input_gain);
    virtual ~LocalItoAudioCodec();

    bool LocalOpen(int sample_rate);
    bool LocalWrite(const int16_t* data, size_t samples);
    bool LocalMute(bool muted);
    bool LocalFlush();
    bool LocalPlaying() const;
    bool LocalSetVolume(int volume);
    bool LocalStartCapture();
    bool LocalReadCapture(int16_t* data, size_t samples);
    bool LocalEndCapture();

    virtual void SetOutputVolume(int volume) override;
    virtual void EnableInput(bool enable) override;
    virtual void EnableOutput(bool enable) override;
};

#endif // LOCAL_ITO_AUDIO_CODEC_H
