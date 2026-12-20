#include <iostream>
#include <cstdint>
#include "freertos/idf_additions.h"
#include "i2s_bus.hpp"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static QueueHandle_t msg_queue;
constexpr std::uint8_t msg_queue_len = 10; //change if needing more
constexpr const char* main_tag = "MAIN";

extern "C" void app_main(void)
{
    //set up the queue used for the project. Will iterate this when I learn more
    msg_queue = xQueueGenericCreate(msg_queue_len, sizeof(int), queueQUEUE_TYPE_SET);
    if(msg_queue == nullptr)
    {
        ESP_LOGE(main_tag, "queue creation has failed");
    }

    //I have no use for a queue just yet, but when I do be sure
    //to imeplement the xQueueGenericSend() and the xQueueReceive()
    //be sure to fill out all values and look at example at the file directory below
    //examples\system\freertos\basic_freertos_smp_usage
    //set up the controllers and intialize the channel for TX speaker output.
    speaker::i2s_speaker_tx_init();

    //create the RTOS task and create the super loop (queue based approach will come next)
    //can never return values or return from the function, they can delete themselves though
    //https://www.freertos.org/Documentation/02-Kernel/04-API-references/01-Task-creation/01-xTaskCreate. Need to read because determining these parameters is super valuable to optimize
    xTaskCreate(speaker::i2s_speaker_write, "i2s_speaker_write", 4096, nullptr, 5, nullptr);


    std::cout << "Hello World!\n";
}
