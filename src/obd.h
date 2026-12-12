#pragma once
#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>

// 固定目标 MAC
#define TARGET_OBD_MAC "35:FB:6B:71:79:3B"

// 【务必用 LightBlue 核对 B26 真实 UUID，不对就改这里】
#define OBD_SERVICE_UUID "0000ffe0-0000-1000-8000-00805f9b34fb"
#define OBD_CHR_TX_UUID  "0000ffe1-0000-1000-8000-00805f9b34fb"
#define OBD_CHR_RX_UUID  "0000ffe1-0000-1000-8000-00805f9b34fb"

// 和 VentPuck 原有 g_live 对齐
struct LiveData {
  uint16_t rpm = 0;
  uint16_t speed = 0;
  int16_t coolantTemp = 0;
  bool valid = false;
};

class OBDManager {
public:
  OBDManager();
  void begin();
  void loop();
  bool isObdSessionActive();
  LiveData getLive();

private:
  BLEClient *pClient = nullptr;
  BLERemoteCharacteristic *pChrTx = nullptr;
  BLERemoteCharacteristic *pChrRx = nullptr;

  bool _bleConnected = false;
  bool _elmReady = false;
  unsigned long lastPidPoll = 0;
  String rxBuffer;
  LiveData live;

  void startScan();
  void onBleConnected();
  void sendElmCmd(const char *cmd);
  void parseElmLine(String line);
  void resetAll();
};

extern OBDManager obd;
