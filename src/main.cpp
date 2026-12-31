#include "MenuManager.hpp"
#include "CommManager.hpp"

#include <M5unified.h>
#include <Arduino.h>

/*Set to your screen resolution*/
//#define TFT_HOR_RES   128
//#define TFT_VER_RES   128

// Task 1 -> Execute the Comm loop (Receive -> Transmit -> print on Screen -> Send reply)
// Task 2 -> Check for knob and in case of trigger execute action (How do you do an optimal hardware interrupt?) 

MenuManager MM;
CommManager CM;

bool HaveDisplay = true;

void On_ReceiveESPNOW(const esp_now_recv_info_t *info, const uint8_t *Message, int Size) {
  const uint8_t *MacAddress = info->src_addr;
  CM.ReceiveCommandESPNOW(MacAddress, Message, Size);
}

void setup() {

  // Initialize DroneBeeT AtomS3
  auto cfg = M5.config();
  M5.begin(cfg);

  m5::board_t board = M5.getBoard();
  if (board ==m5::board_t::board_M5AtomS3U) {
    HaveDisplay = false;
  }

  MM.StartMenu();

  // Initialize Serial Comm for PC control
  Serial.begin(115200);
  Serial.setRxBufferSize(2048);
  Serial.setTimeout(1000);
  Serial.flush();

  // Initialize WiFi for ESPNOW connection
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  esp_now_register_recv_cb(On_ReceiveESPNOW);
  MM.InterfaceMenu("None", "None", "None");

}

void loop() {
  M5.update();
  if (CM.Waiting4Reply == false) {
    CM.ReceiveCommand();
  }
  if (CM.ESPNOWReiceved == true) {
    sprintf(CM.ValueCharArray, "%f", CM.WBTReply.Value);
    if (VERBOSE==1){MM.UpdateMenu("None", CM.WBTReply.Command, CM.ValueCharArray);}
    CM.SendReply(CM.WBTReply.Command, CM.ValueCharArray, "N");
    CM.ESPNOWReiceved = false;
    CM.Waiting4Reply = false;
  }
}
  
