#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

#define SLEEP_TIME_MS   500

static const struct gpio_dt_spec leds[ 3 ] = { 
	GPIO_DT_SPEC_GET( DT_ALIAS(led0), gpios ),
	GPIO_DT_SPEC_GET( DT_ALIAS(led1), gpios ),
	GPIO_DT_SPEC_GET( DT_ALIAS(led2), gpios )
 };

int main(void)
{
	int ret;

	for (int i = 0; i < 3; i++) {
		if (leds[i].port != NULL) {
			printf("Found LED at %s pin %d\n",
			       leds[i].port->name, leds[i].pin);
		}

		if (!gpio_is_ready_dt(&leds[i])) {
			return 0;
		}

		ret = gpio_pin_configure_dt(&leds[i], GPIO_OUTPUT_ACTIVE);
		if (ret < 0) {
			return 0;
		}

		ret = gpio_pin_set_dt( &leds[ i ], true );
		if (ret < 0) {
			return 0;
		}
	}

	int count	 = 0;

	while (1) {
		for (int i = 0; i < 3; i++) {
			ret = gpio_pin_set_dt( &leds[ i ], (count + i) % 3 ? false : true );
			if (ret < 0) {
				return 0;
			}		
			printf("led[%d] = %s\n", i, (count + i) % 3 ? "OFF" : "ON" );

		}

		printf( "\n" );

		count++;

		k_msleep(SLEEP_TIME_MS);
	}

	return 0;
}
