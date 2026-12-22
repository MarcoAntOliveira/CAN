#include <Arduino.h>
#include <micro_ros_platformio.h>

#include <rcl/rcl.h>
#include <rclc/rclc.h>

#include <std_msgs/msg/int32.h>

#if !defined(MICRO_ROS_TRANSPORT_ARDUINO_SERIAL)
#error This example is only avaliable for Arduino framework with serial transport.
#endif



rcl_publisher_t publisher;
std_msgs__msg__Int32 msg;

rclc_support_t support;
rcl_allocator_t allocator;
rcl_node_t node;

#define RCCHECK(fn) { rcl_ret_t temp_rc = fn; if((temp_rc != RCL_RET_OK)){error_loop();}}
#define RCSOFTCHECK(fn) { rcl_ret_t temp_rc = fn; if((temp_rc != RCL_RET_OK)){}}

// Error handle loop
void error_loop() {
  while (1) {
    delay(100);
  }
}

TaskHandle_t taskCallbackHandle = NULL;
void vTaskCallback(void *pvParameters);

void setup() {
  // Transporte serial (não use Serial.print para debug, ele é o canal do micro-ROS)
  Serial.begin(115200);
  set_microros_serial_transports(Serial);
  delay(2000);

  allocator = rcl_get_default_allocator();

  RCCHECK(rclc_support_init(&support, 0, NULL, &allocator));
  RCCHECK(rclc_node_init_default(&node, "micro_ros_platformio_node", "", &support));

  RCCHECK(rclc_publisher_init_default(
    &publisher,
    &node,
    ROSIDL_GET_MSG_TYPE_SUPPORT(std_msgs, msg, Int32),
    "micro_ros_platformio_node_publisher"));

  msg.data = 0;

  // Ordem correta: função, nome, pilha, parâmetro, prioridade, &handle
  xTaskCreate(
      vTaskCallback,
      "TASKROS1",
      4096,
      NULL,
      1,
      &taskCallbackHandle
  );
}

void loop() {
  // Tudo acontece na task. Só libera a CPU.
  vTaskDelay(pdMS_TO_TICKS(1000));
}

void vTaskCallback(void *pvParameters) {
  for (;;) {
    RCSOFTCHECK(rcl_publish(&publisher, &msg, NULL));
    msg.data++;
    // Publica a cada 20 ms (50 Hz) e libera CPU para evitar watchdog
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}