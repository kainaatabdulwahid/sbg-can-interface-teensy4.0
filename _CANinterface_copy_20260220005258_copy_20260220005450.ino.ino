#include <Arduino.h>
#include <FlexCAN_T4.h>

FlexCAN_T4<CAN1, RX_SIZE_256, TX_SIZE_16> Can0;

// Variables for decoded values
float velocity_x = NAN, velocity_y = NAN, velocity_z = NAN;
float acceleration_x = NAN, acceleration_y = NAN, acceleration_z = NAN;
float slip_angle = NAN, yaw_angle = NAN, delta_yaw = NAN;

void initCAN() {
    Can0.begin();
    Can0.setBaudRate(500000);  // 500 kbps
    Can0.setMaxMB(16);
    Can0.enableFIFO();
    Can0.enableFIFOInterrupt();
    Serial.println("CAN initialized on Teensy 4.0");
}

void decodeCANMessage(const CAN_message_t &message) {
    uint32_t id = message.id;
    const uint8_t *data = message.buf;

    switch (id) {

        case 0x139:
            velocity_x = (int16_t)(data[1] << 8 | data[0]) * 0.01;
            velocity_y = (int16_t)(data[3] << 8 | data[2]) * 0.01;
            velocity_z = (int16_t)(data[5] << 8 | data[4]) * 0.01;
            break;

        case 0x121:
            acceleration_x = (int16_t)(data[1] << 8 | data[0]) * 0.01;
            acceleration_y = (int16_t)(data[3] << 8 | data[2]) * 0.01;
            acceleration_z = (int16_t)(data[5] << 8 | data[4]) * 0.01;
            break;

        case 0x220:
            slip_angle = (int16_t)(data[3] << 8 | data[2]) * 0.0001;
            break;

        case 0x132:
            yaw_angle = (int16_t)(data[5] << 8 | data[4]) * 0.0001;
            break;

        case 0x124:
            delta_yaw = (int16_t)(data[5] << 8 | data[4]) * 0.001;
            break;
    }
}

void displayData() {
    if (!isnan(velocity_x) && !isnan(acceleration_x) &&
        !isnan(slip_angle) && !isnan(yaw_angle) &&
        !isnan(delta_yaw)) {

        Serial.printf("Velocity: X=%.2f m/s, Y=%.2f m/s, Z=%.2f m/s\n",
                       velocity_x, velocity_y, velocity_z);

        Serial.printf("Acceleration: X=%.2f m/s², Y=%.2f m/s², Z=%.2f m/s²\n",
                       acceleration_x, acceleration_y, acceleration_z);

        Serial.printf("Slip Angle: %.4f radians\n", slip_angle);
        Serial.printf("Yaw Angle: %.4f radians\n", yaw_angle);
        Serial.printf("Delta Yaw: %.3f radians/s\n", delta_yaw);

        // Reset values
        velocity_x = velocity_y = velocity_z = NAN;
        acceleration_x = acceleration_y = acceleration_z = NAN;
        slip_angle = yaw_angle = delta_yaw = NAN;
    }
}

void setup() {
    Serial.begin(115200);
    while (!Serial);

    Serial.println("Initializing CAN Receiver (Teensy 4.0)...");
    initCAN();
}

void loop() {
    CAN_message_t msg;

    if (Can0.read(msg)) {
        decodeCANMessage(msg);
    }

    displayData();
}
