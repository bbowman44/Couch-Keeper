#include "i2s_bus.hpp"

#include <iostream>
#include <vector>
#include <cstdint>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2s_std.h"
#include "esp_err.h"


constexpr gpio_num_t i2s_std_bclk  =  GPIO_NUM_26;
constexpr gpio_num_t i2s_std_ws    =  GPIO_NUM_25;
constexpr gpio_num_t i2s_std_dout  =  GPIO_NUM_27;
constexpr int bytes_per_second     =  32000;            // total streamed bytes per second based on std_cfg clk_cfg and slot_cfg
constexpr int startup_duration     =  2;                // time in seconds
constexpr int alert_duration       =  5;                // time in seconds

constexpr int buff_size = 2048; //don't know what size to use but for now I am using the example size just for now

namespace speaker {

    static i2s_chan_handle_t tx_chan; //I2S TX channel handler like in example

    //this cpp file is an implementation to take away what is needed from the i2s_std_example_main.c in cpp
    //this file implements the simplex usage of the TX controller for speaker output. No RX is needed for this project.
    void i2s_speaker_tx_init()
    {
        //set up the config first and the new channel with the config
        i2s_chan_config_t tx_chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_AUTO, I2S_ROLE_MASTER);
        tx_chan_cfg.auto_clear_after_cb = true;
        ESP_ERROR_CHECK(i2s_new_channel(&tx_chan_cfg, &tx_chan, nullptr)); //null for the RX channel because we are not using and we are implementing in simplex mode anyways. Plus limitations due to esp32 makes it to where we need to configure on two controllers anyways if we did

        //next we need to initialize the channels we just made by creating our configurations of the standard mode now.
        i2s_std_config_t tx_std_cfg = {
            .clk_cfg  = I2S_STD_CLK_DEFAULT_CONFIG(16000),
            .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO),
            .gpio_cfg = {
                .mclk = I2S_GPIO_UNUSED,    // some codecs may require mclk signal, this example doesn't need it
                .bclk = i2s_std_bclk,
                .ws   = i2s_std_ws,
                .dout = i2s_std_dout,
                .din  = I2S_GPIO_UNUSED,
                .invert_flags = {
                    .mclk_inv = false,
                    .bclk_inv = false,
                    .ws_inv   = false,
                },
            },
        };

        //then we initialize the standard mode after we made the config and use the controller tx channel we made earlier as well.
        ESP_ERROR_CHECK(i2s_channel_init_std_mode(tx_chan, &tx_std_cfg));
    }

    void wavetable_generation(Tone_Duration Duration, int buff_size, std::vector<std::int16_t>& w_buff)
    {
        if(Duration == Tone_Duration::TwoSeconds)
        {
            for(int i = 0; i < buff_size; i+=16)
            {
                w_buff.push_back(0);
                w_buff.push_back(383);
                w_buff.push_back(707);
                w_buff.push_back(924);
                w_buff.push_back(1000);
                w_buff.push_back(924);
                w_buff.push_back(707);
                w_buff.push_back(383);
                w_buff.push_back(0);
                w_buff.push_back(-383);
                w_buff.push_back(-707);
                w_buff.push_back(-924);
                w_buff.push_back(-1000);
                w_buff.push_back(-924);
                w_buff.push_back(-707);
                w_buff.push_back(-383);
            }
        }
        if(Duration == Tone_Duration::FiveSeconds)                  //Yes I know this is very naive but I don't want to have to write an entire waveform table generation code algorithm or find one somewhere.
        {                                                           //I am just going to use these two, two seconds for 1000hz and five seconds for 500hz. I don't need anything fancy but if I need other sounds or this doesn't work then I will need to come up with another solution.
            for(int i = 0; i < buff_size; i+=32)
            {
                w_buff.push_back(0);
                w_buff.push_back(639);
                w_buff.push_back(1254);
                w_buff.push_back(1821);
                w_buff.push_back(2317);
                w_buff.push_back(2725);
                w_buff.push_back(3028);
                w_buff.push_back(3214);
                w_buff.push_back(3277);
                w_buff.push_back(3214);
                w_buff.push_back(3028);
                w_buff.push_back(2725);
                w_buff.push_back(2317);
                w_buff.push_back(1821);
                w_buff.push_back(1254);
                w_buff.push_back(639);
                w_buff.push_back(0);
                w_buff.push_back(-639);
                w_buff.push_back(-1254);
                w_buff.push_back(-1821);
                w_buff.push_back(-2317);
                w_buff.push_back(-2725);
                w_buff.push_back(-3028);
                w_buff.push_back(-3214);
                w_buff.push_back(-3277);
                w_buff.push_back(-3214);
                w_buff.push_back(-3028);
                w_buff.push_back(-2725);
                w_buff.push_back(-2317);
                w_buff.push_back(-1821);
                w_buff.push_back(-1254);
                w_buff.push_back(-639);
            }
        }
    }

    //create a method here to calulate the seconds you need for the buffer to loop over

    //create the actual bulk of the work where we will call the create the buffer, preload it, and enable, and finally write to the channel we just made.
    void i2s_speaker_write(void *args)
    {
        //create the buffer and sounds wave we are going to use.
        std::vector<std::int16_t> w_buff;
        w_buff.reserve(buff_size); //going ahead and allocating the vector size instead of having it dynamically allocate everytime we are inserting

        //assign some buffer values depending on the time given
        wavetable_generation(Tone_Duration::FiveSeconds, buff_size, w_buff);//TODO be sure to change this enum with the needed value when this is called instead of hard passing the enum of the one I want
        size_t w_bytes = buff_size;

        //Even though this is optional I am choosing to preload the data beforehand since the tone will be the same regardless.
        //In the real implemantation I may have two sound waves to use so I will have to see if I can preload both or if I will have to skip this step and load dynamically
        while(w_bytes == buff_size)
        {
            ESP_ERROR_CHECK(i2s_channel_preload_data(tx_chan, w_buff.data(), buff_size, &w_bytes));
        }

        //Here we are enabling the TX channel first before we write the i2s data to the sensor.
        ESP_ERROR_CHECK(i2s_channel_enable(tx_chan));
        int bytes_sent = 0;
        //for now we use the super loop but in the future we will have a queue and/or wait condition that checks if something has happened
        //if something happened then we will free the loop then execute on the proper functionality of it.
        while (bytes_sent < (bytes_per_second * alert_duration)) { //TODO be sure to change this here to be variable depending on the seconds
            if (i2s_channel_write(tx_chan, w_buff.data(), buff_size, &w_bytes, 1000) == ESP_OK) {
                bytes_sent += buff_size;
                std::cout << "Write Task: i2s total write of " << bytes_sent << " bytes\n";
            } else {
                std::cout << "Write Task: i2s write failed\n";
            }
            //vTaskDelay(pdMS_TO_TICKS(200)); //this waits 200ms to make the noise again, can remove if tone is persistent after loop iteration change
        }
        i2s_channel_disable(tx_chan);
        vTaskDelete(nullptr);
    }
}
