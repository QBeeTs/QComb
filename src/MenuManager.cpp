#include "MenuManager.hpp"

void MenuManager::InitTitle(String Title) {
    M5.Lcd.clear();
    M5.Lcd.setFont(&fonts::FreeMonoBold9pt7b);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(BLACK);
    //M5.Lcd.drawLine(0,5,128,5,ORANGE);
    //M5.Lcd.drawLine(0,40,128,40,ORANGE);
    M5.Lcd.fillRoundRect(0,5,128,35,5,ORANGE);

    M5.Lcd.setCursor(0, 15);
    M5.Lcd.println(Title);
    M5.Lcd.setTextColor(ORANGE);

}

void MenuManager::StartMenu() {
    InitTitle("  QBeeTOS\n");
    M5.Lcd.println(" QComb Mode");
    M5.Lcd.setCursor(0, 90);
    M5.Lcd.println("   Click");
    M5.Lcd.println(" to start!  ");
    while (true) {
        M5.update();
        if(M5.BtnA.wasPressed()) {
            break;
        }
    }
    M5.Lcd.clear();
}

void MenuManager::InterfaceMenu(String Dev = "None", String Comm = "None", String Val = "None") {
    InitTitle(" QCOMB Logs  \n\n");
    M5.Lcd.setCursor(0, 50);
    M5.Lcd.println("D:" + Dev);
    M5.Lcd.setCursor(0, 70);
    M5.Lcd.println("C:" + Comm + "\n");
    M5.Lcd.setCursor(0, 90);
    M5.Lcd.println("V:" + Val + "\n");

}

void MenuManager::UpdateMenu(String Dev = "None", String Comm = "None", String Val = "None") {
    M5.Lcd.fillRect(20, 50, 128, 128, BLACK);
    M5.Lcd.setCursor(20, 50);
    M5.Lcd.println(Dev);
    M5.Lcd.setCursor(20, 70);
    M5.Lcd.println(Comm);
    M5.Lcd.setCursor(20, 90);
    M5.Lcd.println(Val);

}

void MenuManager::DebugInterface(String DebugText) {
    M5.Lcd.setCursor(0, 10);
    M5.Lcd.println(DebugText);
}
