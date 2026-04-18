#include <Wire.h>
#include <MPU6050.h>

MPU6050 mpu;

const int motorPin1 = 8;  // First motor or LED pin
const int motorPin2 = 9;  // Second motor or LED pin
const int threshold = 15000;  // Threshold for triggering the motor

void setup() {
  Serial.begin(9600);
  Wire.begin();
  mpu.initialize();

  if (!mpu.testConnection()) {
    Serial.println("MPU6050 not connected!");
    while (1); // Stay here if connection fails
  }

  // Set the motor pins as output
  pinMode(motorPin1, OUTPUT);
  pinMode(motorPin2, OUTPUT);
}

void loop() {
  // Read the accelerometer data
  int16_t ax, ay, az;
  mpu.getAcceleration(&ax, &ay, &az);

  // Check if the Y-axis acceleration is below the threshold
  if (ay < threshold) {
    digitalWrite(motorPin1, HIGH);  // Turn on first motor
    digitalWrite(motorPin2, HIGH);  // Turn on second motor
  } else {
    digitalWrite(motorPin1, LOW);   // Turn off first motor
    digitalWrite(motorPin2, LOW);   // Turn off second motor
  }

  // Print the accelerometer data to the serial monitor
  Serial.print("Accelerometer: ");
  Serial.print(ax);
  Serial.print(", ");
  Serial.print(ay);
  Serial.print(", ");
  Serial.println(az);

  // Add a small delay
  delay(500);
}
