#include <Arduino_BuiltIn.h>

#include <HardwareSerial.h>
#include "driver/gpio.h"
#include "driver/uart.h"


  class HalfDuplexSoftwareSerial : public HardwareSerial
  {
    public:
      HalfDuplexSoftwareSerial(int8_t txPin):
        HardwareSerial(1), _txPin(txPin) {
      }
      void enableTx() { pinMode(_txPin, OUTPUT); }
      void disableTx() { pinMode(_txPin, INPUT_PULLUP); }
    private:
      uint8_t _txPin;
  };

//HalfDuplexSoftwareSerial mySerial(20);
HardwareSerial mySerial(1);


#define UART_PORT UART_NUM_1
#define TX_RX_GPIO GPIO_NUM_5
void setup() {
  Serial.begin(115200);
  mySerial.setTxBufferSize(0);
  mySerial.begin(115200, SERIAL_8N1, 5, 5);
  
  
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << TX_RX_GPIO),
        .mode = GPIO_MODE_OUTPUT, // Open-drain + input
        .pull_up_en = GPIO_PULLUP_ENABLE,              // Enable pull-up
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&io_conf);

    // 2. Configure UART
    uart_config_t uart_config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };
    uart_param_config(UART_PORT, &uart_config);

    // 3. Attach UART TX to the GPIO (RX disconnected)
    uart_set_pin(UART_PORT, TX_RX_GPIO, TX_RX_GPIO, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
}


uint8_t checksum(uint8_t *buf, uint8_t len) {
    uint32_t i, sum = 0;
    for (i = 0; i < len; i++) {
        sum += buf[i];
    }
    return  (uint8_t)(sum % 256);
}

void pin_out() {
      gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << TX_RX_GPIO),
        .mode = GPIO_MODE_OUTPUT, // Open-drain + input
        .pull_up_en = GPIO_PULLUP_ENABLE,              // Enable pull-up
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&io_conf);
    uart_set_pin(UART_PORT, TX_RX_GPIO, TX_RX_GPIO + 1, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
}

void pin_in() {
    /*gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << TX_RX_GPIO),
        .mode = GPIO_MODE_INPUT, // Open-drain + input
        .pull_up_en = GPIO_PULLUP_ENABLE,              // Enable pull-up
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&io_conf);*/
    uart_set_pin(UART_PORT, TX_RX_GPIO + 1, TX_RX_GPIO, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
}
 
bool  sendAndReceive(uint8_t *buffer, uint16_t sendSize, uint16_t recvSize)
{
  //mySerial.enableTx();
 // mySerial.disableListening();
 //pinMode(TX_RX_GPIO, OUTPUT);
 pin_out();
    mySerial.write((uint8_t)0);
    delay(1);
    mySerial.write(buffer, sendSize);
    uart_wait_tx_done(UART_PORT, 1000);

    //delay(1);
    pin_in();
   //pinMode(TX_RX_GPIO, INPUT_PULLDOWN);
   // mySerial.enableListening();
    //mySerial.disableTx();
    //delay(1);
#if 1

  Serial.printf("Available %d\n", mySerial.available());
  // readback ourselves
    for(int i=0; i<=sendSize; i++) {
      int c = mySerial.read();
      if (c < 0) break;
      Serial.printf("%02hhx:", c);
    }
    Serial.printf("\n");
  #endif

    int l = mySerial.readBytes(buffer, recvSize);
    Serial.printf("Pre-received %d; ", l);
    for(int i=0; i<l; i++) {
      Serial.printf(" %02hhx:", buffer[i]);
    }
    Serial.printf("\n");

    if (buffer[0] == 0xcf) {
      Serial.println("Missing 0xfc, patching");
      for(int i=l; i > 0; i--) {
        buffer[i] = buffer[i - 1];
      }
      buffer[0] = 0xfc;
      l+=1;
    }
    if (buffer[0] == 0xfe || buffer[0] == 0xff) {
      Serial.println("0xfe/0x start-code patching");
      buffer[0] = 0xfc;
    }
    Serial.printf("Received %d; ", l);
    for(int i=0; i<l; i++) {
      Serial.printf(" %02hhx:", buffer[i]);
    }
    Serial.printf("\n");
    
    return true;
}

void loop() {
  Serial.printf("\n");
  //for(int id = 0; id < 16; id++) {
  int id = 6;
    uint8_t buffer[] = { 0xFC, 0xCF, id, 0x01/*cmd*/, 0x00, 0x00, 0x00, 0x00, 0x00, 0xED };
    buffer[8] = checksum(buffer+2, 6);
    sendAndReceive(buffer, 10, 10);
    //Serial.printf("Got result %d %d\n", id, (buffer[0] == 0xFC && buffer[1] == 0xCF && buffer[2] == id && buffer[3] == 0xAA));
    delay(5000);
//}
/*

    position = (position < -118 ? 2 : position > 118 ? 138 : position + 120);
    time = (time < 300 ? 300 : time > 5000 ? 5000 : time) / 20;
    
    buffer[8] = checksum(buffer+2, 6);
    return sendAndReceive(buffer, 10, 1) && buffer[0] - 0xAA == id;
}
*/    
  if(true) {
    for (int i=0; i < 100 ; i++) {
      int position = 2 * i;
      int time = 300 /20;
      uint8_t buffer[] = { 0xFA, 0xAF, id, 0x01, (uint8_t)position, (uint8_t)time, 0x00, 0x00, 0x00, 0xED };
      buffer[8] = checksum(buffer+2, 6);
      sendAndReceive(buffer, 10, 10);
      //Serial.printf("Got result %d %d\n", id, (buffer[0] == 0xFC && buffer[1] == 0xCF && buffer[2] == id && buffer[3] == 0xAA));
      delay(100);
    }
}
if(false) {
  int speed = 128;
int dir = 0xfd;
 uint8_t speedHi = (speed & 0xFF00) >> 8;
    uint8_t speedLo = speed & 0x00FF;
    uint8_t buffer[] = { 0xFA, 0xAF, id, 0x01/*cmd*/, dir, 0x00, speedHi, speedLo, 0x00, 0xED };
    buffer[8] = checksum(buffer+2, 6);
    sendAndReceive(buffer, 10, 1);
}
}
