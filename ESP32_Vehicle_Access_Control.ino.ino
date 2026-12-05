
#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <ESP32Servo.h>

// Hardware pins
#define SERVO_PIN 18
#define RED_LED 25
#define GREEN_LED 26
#define BUZZER 27

// BLE UUIDs
#define SERVICE_UUID "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID "4fafc202-1fb5-459e-8fcc-c5c9c331914b"

Servo doorServo;

BLEServer *pServer = nullptr;

const int LOCK_POSITION = 0;
const int UNLOCK_POSITION = 90;

const unsigned long LED_DURATION = 5000;

unsigned long indicationStartTime = 0;
bool indicationActive = false;

// Turn OFF LEDs and buzzer
void clearIndicators() {
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(BUZZER, LOW);

  indicationActive = false;
}

// Lock vehicle
void lockVehicle() {
  doorServo.write(LOCK_POSITION);

  clearIndicators();

  Serial.println("VEHICLE LOCKED");
}

// Correct authentication
void accessGranted() {
  doorServo.write(UNLOCK_POSITION);

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(BUZZER, LOW);

  indicationStartTime = millis();
  indicationActive = true;

  Serial.println("ACCESS GRANTED - GREEN LED FOR 5 SECONDS");
}

// Incorrect authentication
void accessDenied() {
  doorServo.write(LOCK_POSITION);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);
  digitalWrite(BUZZER, HIGH);

  indicationStartTime = millis();
  indicationActive = true;

  Serial.println("ACCESS DENIED - RED LED AND BUZZER FOR 5 SECONDS");
}

// BLE callbacks
class MyServerCallbacks : public BLEServerCallbacks {

  void onConnect(BLEServer *server) override {
    Serial.println("Android connected");
  }

  void onDisconnect(BLEServer *server) override {
    Serial.println("Android disconnected");
    BLEDevice::startAdvertising();
  }
};

// BLE command callbacks
class MyCharacteristicCallbacks :
  public BLECharacteristicCallbacks {

  void onWrite(BLECharacteristic *characteristic) override {

    String command =
      String(characteristic->getValue().c_str());

    command.trim();
    command.toUpperCase();

    Serial.print("Received command: ");
    Serial.println(command);

    if (command == "SUCCESS") {
      accessGranted();
    }
    else if (command == "FAIL" || command == "FAILED") {
      accessDenied();
    }
    else if (command == "LOCK") {
      lockVehicle();
    }
    else {
      Serial.println("Unknown command");
    }
  }
};

void setup() {

  Serial.begin(115200);

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  clearIndicators();

  // Servo setup
  doorServo.setPeriodHertz(50);
  doorServo.attach(SERVO_PIN, 500, 2400);

  lockVehicle();

  // BLE setup
  BLEDevice::init("ESP32_Vehicle_Lock");

  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  BLEService *pService =
    pServer->createService(SERVICE_UUID);

  BLECharacteristic *pCharacteristic =
    pService->createCharacteristic(
      CHARACTERISTIC_UUID,
      BLECharacteristic::PROPERTY_WRITE |
      BLECharacteristic::PROPERTY_WRITE_NR
    );

  pCharacteristic->setCallbacks(
    new MyCharacteristicCallbacks()
  );

  pService->start();

  BLEAdvertising *pAdvertising =
    BLEDevice::getAdvertising();

  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(true);
  pAdvertising->setMinPreferred(0x06);
  pAdvertising->setMinPreferred(0x12);

  BLEDevice::startAdvertising();

  Serial.println("-----------------------------");
  Serial.println("VEHICLE ACCESS CONTROL READY");
  Serial.println("Green LED: 5 seconds");
  Serial.println("Red LED + Buzzer: 5 seconds");
  Serial.println("-----------------------------");
}

void loop() {

  // Automatically turn OFF indicators after 5 seconds
  if (indicationActive &&
      millis() - indicationStartTime >= LED_DURATION) {

    clearIndicators();

    Serial.println("5 SECONDS COMPLETED - INDICATORS OFF");
  }

  delay(10);
}
