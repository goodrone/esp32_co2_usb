#include <stdio.h>
#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "iot_button.h"
#include "button_gpio.h"

static const char* TAG = "esp32_experiment";

#define INPUT_GPIO   GPIO_NUM_9
#define OUTPUT_GPIO  GPIO_NUM_21

const button_config_t btn_cfg = {0};
const button_gpio_config_t btn_gpio_cfg = {
    .gpio_num = GPIO_NUM_9,
    .active_level = 1,
};

static void on_button_press_down(void *arg,void *usr_data)
{
    ESP_LOGI(TAG, "DOWN");
    gpio_set_level(OUTPUT_GPIO, 1);
}

static void on_button_press_up(void *arg,void *usr_data)
{
    ESP_LOGI(TAG, "UP");
    gpio_set_level(OUTPUT_GPIO, 0);
}

void app_main(void)
{
    // Configure INPUT_GPIO as input with pulldown
    gpio_config_t io_conf_input = {
        .pin_bit_mask = (1ULL << INPUT_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_ENABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf_input);

    // Configure OUTPUT_GPIO as output
    gpio_config_t io_conf_output = {
        .pin_bit_mask = (1ULL << OUTPUT_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf_output);

    button_handle_t gpio_btn = NULL;
    esp_err_t ret = iot_button_new_gpio_device(&btn_cfg, &btn_gpio_cfg, &gpio_btn);
    if (ret == ESP_OK) {
        iot_button_register_cb(gpio_btn, BUTTON_PRESS_DOWN, NULL, on_button_press_down, NULL);
        iot_button_register_cb(gpio_btn, BUTTON_PRESS_UP, NULL, on_button_press_up, NULL);
    } else {
        ESP_LOGE(TAG, "Button create failed");
    }
}
