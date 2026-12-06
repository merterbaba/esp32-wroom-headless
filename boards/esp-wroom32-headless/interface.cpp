#include "core/powerSave.h"
#include "hal/device.h"
#include <driver/gpio.h>
#include <interface.h>

#define CC1101_NRF24_CS 15
#define NRF24_CE 4

static void __attribute__((constructor)) _early_spi_deselect() {
    gpio_reset_pin((gpio_num_t)CC1101_NRF24_CS);
    gpio_set_direction((gpio_num_t)CC1101_NRF24_CS, GPIO_MODE_OUTPUT);
    gpio_set_level((gpio_num_t)CC1101_NRF24_CS, 1);

    gpio_reset_pin((gpio_num_t)NRF24_CE);
    gpio_set_direction((gpio_num_t)NRF24_CE, GPIO_MODE_OUTPUT);
    gpio_set_level((gpio_num_t)NRF24_CE, 0);
}

void _setup_gpio() {
    bruceConfigPins.rotation = 1;
    bruceConfigPins.irTx = 2;
    bruceConfigPins.i2c_bus = {(gpio_num_t)21, (gpio_num_t)22};
    bruceConfigPins.rfTx = 21;
    bruceConfigPins.rfRx = 22;
    bruceConfigPins.uart_bus = {(gpio_num_t)3, (gpio_num_t)1};
    bruceConfigPins.gps_bus = {(gpio_num_t)3, (gpio_num_t)1};
    bruceConfigPins.badusb_bus = {(gpio_num_t)3, (gpio_num_t)1};
    bruceConfigPins.outer_bus = {(gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)15};
    bruceConfigPins.PN532_bus = {(gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)15};
    bruceConfigPins.CC1101_bus = {(gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)15, (gpio_num_t)2};
    bruceConfigPins.NRF24_bus = {(gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)15, (gpio_num_t)4};
    bruceConfigPins.SDCARD_bus = {(gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)12};

    pinMode(bruceConfigPins.CC1101_bus.cs, OUTPUT);
    digitalWrite(bruceConfigPins.CC1101_bus.cs, HIGH);
    pinMode(bruceConfigPins.NRF24_bus.cs, OUTPUT);
    digitalWrite(bruceConfigPins.NRF24_bus.cs, HIGH);
    pinMode(bruceConfigPins.NRF24_bus.io0, OUTPUT);
    digitalWrite(bruceConfigPins.NRF24_bus.io0, LOW);
}

void _post_setup_gpio() {
}

void _setBrightness(uint8_t brightval) {
    (void)brightval;
}

void InputHandler(void) {
}

void powerOff() {
    esp_deep_sleep_start();
}

void checkReboot() {
}
