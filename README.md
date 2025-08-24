The aim of this demo is to control an UBTech servomotor from an ESP32 in Arduino IDE.

This code is completely horrific, not a library, barely readable, etc.

So why am I publishing this? Well I hit several annoying issues, that I thought would be nice to be Google-able. Consider this a glorified blog post

You can find a bit of code and "documentation" (well pinout) at https://github.com/clopresti/Arduino-UBTECH
but anyway pinout is (starting from rotating head): GND then VCC then DATA

"VCC" is expected to be 7V-ish. FWIW I couldn't get the servo to work under 5V. So I have it under 9V using an USB-C thingy

The "DATA" pin is simple UART (115200)... except it is half-duplex. It's not too fancy, but still pretty annoying to handle.

I had tried various combinations of setting up gpio then setting up uart, to be able to handle half-duplex without reprogamming UART block, and it failed.

So, I end up using a fake GPIO (warning: that it is actually a real pin, I just assume there is nothing connected to that pin).

At the end of the day, my method for half-duplex UART is:

`uart_set_pin(UART_PORT, TX_RX_GPIO, TX_RX_GPIO + 1, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);`

when TX
(+ 1 is the "fake" GPIO, use whatever else you want)

`uart_set_pin(UART_PORT, TX_RX_GPIO + 1, TX_RX_GPIO, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);`

when RX

and `uart_wait_tx_done(UART_PORT, 1000);` to "properly" switch between them

It is still far from perfect. At the transition between TX and RX. It happens quite often that there is a noisy "1" bit added at the beginning of the transmission (and thus losing the last bit of the byte). Or that a whole byte is lost.

Current code is hardcoded for servo ID 6, and slowly rotates the servo by setting its position, but there is also a commented-out code to control it by speed. (though either way go see https://github.com/clopresti/Arduino-UBTECH )

