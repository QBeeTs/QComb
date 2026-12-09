#ifndef __MenuManager_H
#define __MenuManager_H

#include <M5unified.h>
#include <Arduino.h>

// This class is managing the graphical interface on the microcontroller screen

class MenuManager {
    public:
        /* Menu Parameters */
        int MenuIndex = 0;
        int CommIndex = 0;

        /* General Menu methods */
        bool WaitForClick();    // Wait for the screen to be clicked
        void InitTitle(String Title);   // Initialize title header
        
        /* Single Menu methods */
        void StartMenu();   // Initialize the first menu screen
        void InterfaceMenu(String Dev, String Comm, String Val);    // QCombOS logging view composer
        void UpdateMenu(String Dev, String Comm, String Val);   // QCombOS logging composer updater
        void DebugInterface(String DebugText);  // Debug page for testing

};

#endif
