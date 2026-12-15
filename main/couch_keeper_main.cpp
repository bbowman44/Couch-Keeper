#include <iostream>
#include "i2s_bus.hpp"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

extern "C" void app_main(void)
{
    //set up the controllers and intialize the channel for TX speaker output.
    speaker::i2s_speaker_tx_init();

    //create the RTOS task and create the super loop (queue based approach will come next)
    //can never return values or return from the function, they can delete themselves though
    //https://www.freertos.org/Documentation/02-Kernel/04-API-references/01-Task-creation/01-xTaskCreate. Need to read because determining these parameters is super valuable to optimize
    xTaskCreate(speaker::i2s_speaker_write, "i2s_speaker_write", 4096, nullptr, 5, nullptr);
    

    std::cout << "Hello World!\n";
}
