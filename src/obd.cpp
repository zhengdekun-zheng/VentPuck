#include "obd.h"

static void notifyCallback(BLERemoteCharacteristic *pChr, uint8_t *data, size_t len, bool isNotify);
static void connectCallback(BLEClient *pClient);
static void disconnectCallback(BLEClient *pClient);

OBDManager::OBDManager() {}

void OBDManager::begin() {
  BLEDevice::init("VentPuck");
  BLEScan *scan = BLEDevice::getScan();
  scan->setActiveScan(true);
  resetAll();
  startScan();
}

void OBDManager::resetAll() {
  _bleConnected = false;
  _elmReady = false;
  rxBuffer = "";
  live = LiveData{};

  if (pClient) {
    pClient->disconnect();
    delete pClient;
    pClient = nullptr;
  }
  pChrTx = nullptr;
  pChrRx = nullptr;
}

void OBDManager::startScan() {
  BLEScan *scan = BLEDevice::getScan();
  scan->start(5, false);
}

void OBDManager::onBleConnected() {
  _bleConnected = true;
  Serial.println("BLE connected to target MAC, starting ELM wakeup");

  BLERemoteService *svc = pClient->getService(OBD_SERVICE_UUID);
  if (!svc) {
    Serial.println("OBD service not found");
    resetAll();
    delay(1000);
    startScan();
    return;
  }

  pChrTx = svc->getCharacteristic(OBD_CHR_TX_UUID);
  pChrRx = svc->getCharacteristic(OBD_CHR_RX_UUID);
  if (!pChrTx || !pChrRx) {
    Serial.println("TX/RX characteristic missing");
    resetAll();
    delay(1000);
    startScan();
    return;
  }

  if (pChrRx->canNotify()) {
    pChrRx->registerForNotify(notifyCallback);
  }

  // ELM 唤醒初始化序列，模拟手机 App
  sendElmCmd("ATZ\r");
  delay(300);
  sendElmCmd("ATE0\r");
  delay(200);
  sendElmCmd("ATSP0\r");
  delay(200);
  sendElmCmd("0100\r");

  _elmReady = true;
  lastPidPoll = millis();
}

void OBDManager::sendElmCmd(const char *cmd) {
  if (!pChrTx || !_bleConnected) return;
  pChrTx->writeValue((uint8_t *)cmd, strlen(cmd));
  Serial.print("ELM send: "); Serial.println(cmd);
}

void OBDManager::loop() {
  if (!_bleConnected || !_elmReady) return;

  // 轮询 PID 保持通信，维持 B26 绿灯
  if (millis() - lastPidPoll > 350) {
    sendElmCmd("010C\r");  // RPM
    delay(70);
    sendElmCmd("010D\r");  // Speed
    delay(70);
    sendElmCmd("0105\r");  // Coolant temp
    lastPidPoll = millis();
  }
}

bool OBDManager::isObdSessionActive() {
  return _bleConnected && _elmReady && live.valid;
}

LiveData OBDManager::getLive() {
  return live;
}

void OBDManager::parseElmLine(String line) {
  line.trim();
  if (line.length() < 4) return;

  // RPM 010C
  if (line.startsWith("41 0C")) {
    unsigned int a, b;
    sscanf(line.c_str(), "41 0C %X %X", &a, &b);
    live.rpm = (a * 256 + b) / 4;
    live.valid = true;
  }
  // 车速 010D
  if (line.startsWith("41 0D")) {
    unsigned int v;
    sscanf(line.c_str(), "41 0D %X", &v);
    live.speed = v;
  }
  // 水温 0105
  if (line.startsWith("41 05")) {
    unsigned int t;
    sscanf(line.c_str(), "41 05 %X", &t);
    live.coolantTemp = t - 40;
  }
}

static void notifyCallback(BLERemoteCharacteristic *pChr, uint8_t *data, size_t len, bool isNotify) {
  static String buffer;
  for (size_t i = 0; i < len; i++) {
    char c = data[i];
    if (c == '\r' || c == '\n') {
      if (buffer.length() > 0) {
        obd.parseElmLine(buffer);
        buffer = "";
      }
    } else {
      buffer += c;
    }
  }
}

static void connectCallback(BLEClient *pClient) {
  obd.onBleConnected();
}

static void disconnectCallback(BLEClient *pClient) {
  Serial.println("BLE disconnect, restart scan");
  obd.resetAll();
  delay(1000);
  obd.startScan();
}

// 扫描回调：只匹配 MAC，不看名称
class MacScanCallback : public BLEAdvertisedDeviceCallbacks {
  void onResult(BLEAdvertisedDevice advertisedDevice) override {
    String foundMac = advertisedDevice.getAddress().toString();
    if (foundMac.equalsIgnoreCase(TARGET_OBD_MAC)) {
      Serial.print("Found target MAC: ");
      Serial.println(foundMac);
      BLEDevice::getScan()->stop();
      obd.resetAll();

      obd.pClient = BLEDevice::createClient();
      obd.pClient->setConnectCallback(connectCallback);
      obd.pClient->setDisconnectCallback(disconnectCallback);
      obd.pClient->connect(&advertisedDevice);
    }
  }
};
static MacScanCallback scanCb;

OBDManager obd;

void OBDManager::begin() {
  BLEDevice::init("VentPuck");
  BLEDevice::getScan()->setAdvertisedDeviceCallbacks(&scanCb);
  resetAll();
  startScan();
}
