#include "driver/uart.h"
#include "esp_log.h"
#include "freertos/projdefs.h"
#include <stdio.h>

static const char *TAG = "UART";

#define TXD_PIN 17
#define RXD_PIN 16
#define UART_PORT UART_NUM_2

void app_main(void)
{
	uart_config_t uart_config = {
		.baud_rate = 115200,
		.data_bits = UART_DATA_8_BITS,
		.parity = UART_PARITY_DISABLE,
		.stop_bits = UART_STOP_BITS_1,
		.flow_ctrl = UART_HW_FLOWCTRL_DISABLE
	};
	
	uart_driver_install(UART_PORT, 2048, 0, 0, NULL, 0);
	uart_param_config(UART_PORT, &uart_config);
	uart_set_pin(UART_PORT, TXD_PIN, RXD_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
	
	uint8_t data[128];
	
	while(1){
		
		int len = uart_read_bytes(UART_PORT, data, sizeof(data), 100/portTICK_PERIOD_MS);
		
		if (len > 0) {
			char log_buffer[256];
			int offset = 0;
			
			offset += snprintf(log_buffer+offset, sizeof(log_buffer) - offset, "Received %d bytes: ", len);
			for (int i = 0; i < len && offset < sizeof(log_buffer) - 4; i++){
				offset += snprintf(log_buffer + offset,
                               sizeof(log_buffer) - offset,
                               "%02X ", data[i]);
			}
			ESP_LOGI(TAG, "%s", log_buffer);
		}
		vTaskDelay(pdMS_TO_TICKS(10));
		
	}
	
}