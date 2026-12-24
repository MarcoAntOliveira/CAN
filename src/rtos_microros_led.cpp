#include <Arduino.h>
#include <micro_ros_platformio.h>

#include <rcl/rcl.h>
#include <rclc/rclc.h>

#include <std_msgs/msg/int32.h>

#if !defined(MICRO_ROS_TRANSPORT_ARDUINO_SERIAL)
#error This example is only avaliable for Arduino framework with serial transport.
#endif

#define LED1 2
#define LED2 4

rcl_publisher_t publisher1;
std_msgs__msg__Int32 msg1;

rcl_publisher_t publisher2;
std_msgs__msg__Int32 msg2;

rclc_support_t support;
rcl_allocator_t allocator;
rcl_node_t node;

// Protege o micro-ROS (transporte serial) contra acesso simultâneo das tasks
SemaphoreHandle_t rosMutex;

#define RCCHECK(fn) { rcl_ret_t temp_rc = fn; if((temp_rc != RCL_RET_OK)){error_loop();}}
#define RCSOFTCHECK(fn) { rcl_ret_t temp_rc = fn; if((temp_rc != RCL_RET_OK)){}}

void error_loop() {
  while (1) {
    delay(100);
  }
}

TaskHandle_t taskCallbackLed1 = NULL;
void vTaskCallbackLed1(void *pvParameters);

TaskHandle_t taskCallbackLed2 = NULL;
void vTaskCallbackLed2(void *pvParameters);

void setup() {
  Serial.begin(115200);
  set_microros_serial_transports(Serial);
  delay(2000);

  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);

  allocator = rcl_get_default_allocator();

  RCCHECK(rclc_support_init(&support, 0, NULL, &allocator));
  RCCHECK(rclc_node_init_default(&node, "led_node", "", &support));

  RCCHECK(rclc_publisher_init_default(
    &publisher1,
    &node,
    ROSIDL_GET_MSG_TYPE_SUPPORT(std_msgs, msg, Int32),
    "led1_publisher"));

  RCCHECK(rclc_publisher_init_default(
    &publisher2,
    &node,
    ROSIDL_GET_MSG_TYPE_SUPPORT(std_msgs, msg, Int32),
    "led2_publisher"));
    
  msg1.data = 0;
  msg2.data = 0;

  rosMutex = xSemaphoreCreateMutex();

  xTaskCreate(vTaskCallbackLed1, "TASKROS1", 4096, NULL, 1, &taskCallbackLed1);
  xTaskCreate(vTaskCallbackLed2, "TASKROS2", 4096, NULL, 1, &taskCallbackLed2);
}

void loop() {
  vTaskDelay(pdMS_TO_TICKS(1000));
}

// LED1 alterna a cada 500 ms e publica o contador a cada 500 ms
void vTaskCallbackLed1(void *pvParameters) {
  bool estado = false;
  for (;;) {
    estado = !estado;
    digitalWrite(LED1, estado);

    msg1.data++;
    if (xSemaphoreTake(rosMutex, portMAX_DELAY) == pdTRUE) {
      RCSOFTCHECK(rcl_publish(&publisher1, &msg1, NULL));
      xSemaphoreGive(rosMutex);
    }
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

// LED2 alterna a cada 200 ms e publica o contador a cada 200 ms
void vTaskCallbackLed2(void *pvParameters) {
  bool estado = false;
  for (;;) {
    estado = !estado;
    digitalWrite(LED2, estado);

    msg2.data++;
    if (xSemaphoreTake(rosMutex, portMAX_DELAY) == pdTRUE) {
      RCSOFTCHECK(rcl_publish(&publisher2, &msg2, NULL));
      xSemaphoreGive(rosMutex);
    }
    vTaskDelay(pdMS_TO_TICKS(200));
  }
}