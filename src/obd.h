// Copyright © Charlie Howard 2026 All rights reserved
#pragma once
#include <Arduino.h>
#include "dtc.h"

enum ObdState : uint8_t { OBD_STARTING, OBD_SEARCHING, OBD_CONNECTED, OBD_LIVE };
enum ElmPhase : uint8_t {
  ELM_IDLE,
  SEND_ATZ,
  WAIT_ATZ_OK,
  SEND_ATE0,
  WAIT_ATE0_OK,
  SEND_ATL0,
  WAIT_ATL0_OK,
  SEND_ATST,
  WAIT_ATST_OK,
  SEND_ATSP,
  WAIT_ATSP_OK,
  ELM_ACTIVE
};

#define CMD_TIMEOUT       800
#define NO_DATA_TIMEOUT   3000
#define MAX_WAKE_RETRY    3

struct LiveData {
  volatile ObdState state = OBD_STARTING;
struct LiveData {
  volatile ObdState state = OBD_STARTING;
  volatile float rpm = NAN;
  volatile float speedKph = NAN;
  volatile float coolantC = NAN;
  volatile float oilC = NAN;
  volatile float mapKpa = NAN;
  volatile float baroKpa = NAN;
  volatile float batteryV = NAN;
  volatile float ambientC = NAN;
  volatile float iatC = NAN;
  volatile float loadPct = NAN;
  volatile float throttlePct = NAN;
  volatile uint32_t speedStamp = 0;
};

extern LiveData g_live;
extern ElmPhase elmPhase;
extern bool elmReady;
extern uint32_t cmdTimer;
extern uint32_t lastDataTime;
extern uint8_t wakeRetry;
enum Metric : uint8_t { M_BOOST, M_OIL, M_COOLANT, M_RPM, M_SPEED, M_VOLTAGE, M_IAT, M_LOAD, M_THROTTLE };

constexpr int WANT_AMBIENT = 9;

struct WantData {
  volatile uint32_t main = 0x1FF;
  volatile uint32_t secondary = 0;
};

extern WantData g_want;

enum DtcCommand : uint8_t { DTC_NONE, DTC_SCAN, DTC_CLEAR };
enum DtcState : uint8_t { DTCS_IDLE, DTCS_SCANNING, DTCS_DONE, DTCS_ERROR, DTCS_CLEARED };

struct DtcStatus {
  volatile DtcCommand command = DTC_NONE;
  volatile DtcState state = DTCS_IDLE;
  volatile int count = 0;
  char codes[DTC_MAX][6] = {{0}};
};

extern DtcStatus g_dtc;

void obdStart();
void obdStop();
void obdPause(bool pause);
bool obdStopped();
//===== 新增 ELM 自动唤醒配置（复刻手机 App 逻辑）=====
#define OBD_TARGET_MAC "35:FB:6B:71:79:3B"
#define CMD_TIMEOUT 1200
#define MAX_WAKE_RETRY 3
#define NO_DATA_TIMEOUT 3000

enum ElmPhase
{
  ELM_IDLE,
  SEND_ATZ,
  WAIT_ATZ_OK,
  SEND_ATE0,
  WAIT_ATE0_OK,
  SEND_ATL0,
  WAIT_ATL0_OK,
  SEND_ATST,
  WAIT_ATST_OK,
  SEND_ATSP,
  WAIT_ATSP_OK,
  ELM_ACTIVE
};

extern ElmPhase elmPhase;
extern uint8_t wakeRetry;
extern uint32_t cmdTimer;
extern uint32_t lastDataTime;
extern bool elmReady;

void elmStartWakeup();
void elmWakeLoop();
void elmProcessReply(const String &reply);
