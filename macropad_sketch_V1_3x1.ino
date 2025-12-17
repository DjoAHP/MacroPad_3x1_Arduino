// ---------- INCLUSION DES LIBRAIRIES ----------
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Encoder.h>
// Pour les touches multimédia (volume)
#include <HID-Project.h>
#include <HID-Settings.h>
// ___________________________________
// ICONS DES MODES
// #include "mode_bureau.h"
#include "mode_icons/mode_stream.h"
#include "mode_icons/mode_davinci.h"
#include "mode_icons/mode_windows.h"
#include "mode_icons/mode_illustrator.h"
// LOGO INTRO
#include "logo/logo_intro.h"
// ICONS
#include "icons_h/icons_bureau.h"
#include "icons_h/icons_stream.h"
#include "icons_h/icons_davinci.h"
#include "icons_h/icons_illustrator.h"

// POLICE
#include <Fonts/FreeSansBold12pt7b.h>
#include <Fonts/FreeSansBold9pt7b.h>
#include <Fonts/FreeMono9pt7b.h>
#include <Fonts/FreeMonoBoldOblique9pt7b.h>
#include <Fonts/FreeSans9pt7b.h>
#include <Fonts/FreeSerif9pt7b.h>
#include <Fonts/FreeSerifBold9pt7b.h>
#include <Fonts/FreeSerifBoldItalic9pt7b.h>
#include <Fonts/FreeSerifItalic9pt7b.h>
#include <Fonts/Org_01.h>
// Custom
#include "Fonts/Orbitron9px.h"
#include "Fonts/Orbitron_Medium_10.h"
#include "Fonts/roboto_bold9px.h"
#include "Fonts/Rock_Salt9px.h"
#include "Fonts/Schoolbell9px.h"
#include "Fonts/Syncopate7px.h"
#include "Fonts/Syncopate_Bold_10.h"






// ---------- DEFINITION POUR OLED ----------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ---------- DEFINITION POUR ENCODEUR ----------
Encoder myEnc(7, 8);  // Broches D7 et D8
int lastEncoderPos = 0;
int encoderPos = 0;

// Images des modes
const unsigned char* modeImages[] = { mode_windows, mode_stream, mode_davinci, mode_illustrator };

// ---------- DEFINITION POUR BOUTONS ----------
// Broche du bouton de l'encodeur
const int encoderButtonPin = 9;
bool encoderButtonState = false;
bool lastEncoderButtonState = false;

// Broches des touches mécaniques
const int buttonPins[] = { A1, A2, A3 };
bool buttonStates[3] = { false, false, false };
bool lastButtonStates[3] = { false, false, false };

// ---------- DEFINITION DES MODES ----------
const char* modes[] = { "Bureautique", "Stream", "DaVinci Resolve", "Illustrator" };
const char* shortModes[] = { "WINDOWS", "OBS", "DAVINCI", "ILLUSTRA." };  // POUR LE MENU IMAGE
const int NB_MODES = 4;
int currentMode = 0;

// Variables globales
bool isRecording = false;  // État du bouton Rec/Stop
bool inMainMenu = true;    // Mode menu ou actif

// ---------- ENCRAN VEILLE ----------
unsigned long lastActivityTime = 0;         // Dernière activité enregistrée
const unsigned long screenTimeout = 30000;  // Délai de 10 secondes pour la veille
bool screenOn = true;                       // État de l'écran

// ---------- RACCOURCIS POUR MODE STREAM (OBS) ----------
struct Shortcut {
  uint8_t key1;
  uint8_t key2;
  char key3;
};

// Raccourcis pour le mode OBS
const Shortcut streamShortcuts[] = {
  { KEY_LEFT_CTRL, KEY_LEFT_ALT, '1' },  // OBS : Changer de scène 1
  { KEY_LEFT_CTRL, KEY_LEFT_ALT, '2' },  // OBS : Rec/stop
  { KEY_LEFT_CTRL, KEY_LEFT_ALT, '3' }   // OBS : Changer de scène 2
};

// Raccourcis pour le mode Davinci Resolve
const Shortcut montageShortcuts[] = {
  { KEY_LEFT_CTRL, KEY_LEFT_ALT, '4' },  // Davinci Resolve : FG
  { KEY_LEFT_CTRL, KEY_LEFT_ALT, '5' },  // Davinci Resolve : Cute
  { KEY_LEFT_CTRL, KEY_LEFT_ALT, '6' }   // Davinci Resolve : FD
};

// Raccourcis pour le mode Adobe Illustrator
const Shortcut illustratorShortcuts[] = {
  { KEY_LEFT_CTRL, KEY_LEFT_SHIFT, 'i' },  // Exemple : Ouvrir le panneau Info
  { KEY_LEFT_CTRL, KEY_LEFT_SHIFT, 'o' },  // Exemple : Ouvrir le panneau Contour
  { KEY_LEFT_CTRL, KEY_LEFT_SHIFT, 'g' }   // Exemple : Ouvrir le panneau Grille
};


// ---------- PROTOTYPES DES FONCTIONS ----------
void updateDisplay();
void drawIcon(const unsigned char* icon, int x, int y);
void handleButtonPress(int buttonIndex);
void openApplication(const char* appName);
void drawLogo(const unsigned char* logo);
void drawProgressBar(int progress);

// ---------- SETUP ----------
void setup() {
  // Initialisation de l'OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    for (;;)
      ;
  }

  unsigned long startTime = millis();
  unsigned long duration = 2000;

  while (millis() - startTime < duration) {
    display.clearDisplay();
    drawLogo(logo_intro);
    int progress = map(millis() - startTime, 0, duration, 0, 100);
    drawProgressBar(progress);
    display.display();  // Un seul appel à display.display() par boucle
    delay(20);
  }

  // Initialisation des broches des boutons
  for (int i = 0; i < 3; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
  }
  pinMode(encoderButtonPin, INPUT_PULLUP);

  // Initialisation des périphériques HID
  BootKeyboard.begin();
  Consumer.begin();
  delay(2000);  // Délai pour la reconnaissance HID

  // Affichage du menu principal après l'intro
  updateDisplay();

  // Écran veille
  lastActivityTime = millis();
}

// ---------- DRAW LOGO ----------
void drawLogo(const unsigned char* logo) {
  int x = (SCREEN_WIDTH - 30) / 2;
  int y = 0;
  display.drawBitmap(x, y, logo, 30, 30, SSD1306_WHITE);
}

// ---------- DESSINER UNE BARRE DE PROGRESSION ----------
void drawProgressBar(int progress) {
  int barWidth = map(progress, 0, 100, 0, 100);
  int barHeight = 3;
  int xPos = (SCREEN_WIDTH - 100) / 2;
  int yPos = SCREEN_HEIGHT - barHeight;

  display.fillRect(xPos, yPos, 100, barHeight, SSD1306_BLACK);
  display.fillRect(xPos, yPos, barWidth, barHeight, SSD1306_WHITE);
}

// ---------- MISE À JOUR DE L'AFFICHAGE ----------------------------------------------------------
void updateDisplay() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  if (inMainMenu) {
    display.setFont(&Orbitron_Medium_10);
    int textX = 7;
    int textY = 22;
    display.setCursor(textX, textY);
    display.print(shortModes[currentMode]);

    display.setFont();
    int imageX = SCREEN_WIDTH - 42;
    int imageY = (SCREEN_HEIGHT - 32) / 2;
    display.drawBitmap(imageX, imageY, modeImages[currentMode], 32, 32, SSD1306_WHITE);
  } else {
    display.setFont();
    display.setTextSize(1);
    if (currentMode == 0) {
      display.setCursor(0, 0);
      display.print("> Windows");
      drawIcon(chrome_icon, 22, 15);
      drawIcon(airond_icon, 58, 15);
      drawIcon(davinci_icon, 94, 15);
    } else if (currentMode == 1) {
      display.setCursor(0, 0);
      display.print("> OBS");
      drawIcon(obs_left_icon, 22, 15);
      if (isRecording) {
        drawIcon(obs_stop_icon, 58, 15);
      } else {
        drawIcon(obs_rec_icon, 58, 15);
      }
      drawIcon(obs_right_icon, 94, 15);
    } else if (currentMode == 2) {
      display.setCursor(0, 0);
      display.print("> DaVinci (o)");
      drawIcon(davinci_left_icon, 22, 15);
      drawIcon(davinci_cut_icon, 58, 15);
      drawIcon(davinci_right_icon, 94, 15);
    } else if (currentMode == 3) {
      display.setCursor(0, 0);
      display.print("> Illustrator (o)");
      drawIcon(illu_selection_icon, 22, 15);
      drawIcon(illu_direct_icon, 58, 15);
      drawIcon(illu_pipette_icon, 94, 15);
    }
  }
  display.display();
}




// ---------- DESSINER UNE ICÔNE ----------
void drawIcon(const unsigned char* icon, int x, int y) {
  display.drawBitmap(x, y, icon, 16, 16, SSD1306_WHITE);
}

// ---------- LOOP ----------
void loop() {
  unsigned long currentTime = millis();  // Appel unique à millis()

  // Lecture des boutons (touches mécaniques)
  for (int i = 0; i < 3; i++) {
    buttonStates[i] = digitalRead(buttonPins[i]);
    if (buttonStates[i] != lastButtonStates[i]) {
      if (!buttonStates[i]) {  // Appui détecté
        if (!inMainMenu) {
          handleButtonPress(i);
        }
        lastActivityTime = currentTime;  // Utilisation de currentTime
        if (!screenOn) {
          screenOn = true;
          updateDisplay();
        }
      }
      lastButtonStates[i] = buttonStates[i];
    }
  }

  // Lecture du bouton de l'encodeur
  encoderButtonState = digitalRead(encoderButtonPin);
  if (encoderButtonState != lastEncoderButtonState) {
    if (!encoderButtonState) {
      inMainMenu = !inMainMenu;
      lastActivityTime = currentTime;  // Utilisation de currentTime
      if (!screenOn) {
        screenOn = true;
      }
      updateDisplay();
    }
    lastEncoderButtonState = encoderButtonState;
  }

  // Lecture de l'encodeur
  int newEncoderPos = myEnc.read() / 4;
  if (newEncoderPos != lastEncoderPos) {
    lastActivityTime = currentTime;
    if (!screenOn) {
      screenOn = true;
      updateDisplay();
    }
    if (inMainMenu) {
      currentMode = abs(newEncoderPos) % NB_MODES;
      updateDisplay();
    } else {
      if (currentMode == 0 || currentMode == 1) {
        if (newEncoderPos > lastEncoderPos) {
          Consumer.press(MEDIA_VOLUME_DOWN);
          Consumer.release(MEDIA_VOLUME_DOWN);
        } else {
          Consumer.press(MEDIA_VOLUME_UP);
          Consumer.release(MEDIA_VOLUME_UP);
        }
      } else if (currentMode == 2) {
        if (newEncoderPos > lastEncoderPos) {
          BootKeyboard.press(KEY_LEFT_ARROW);
          BootKeyboard.releaseAll();
        } else {
          BootKeyboard.press(KEY_RIGHT_ARROW);
          BootKeyboard.releaseAll();
        }
      } else if (currentMode == 3) {
        // Zoom/Dézoom pour Adobe Illustrator
        if (newEncoderPos > lastEncoderPos) {
          BootKeyboard.press(KEY_LEFT_ALT);  // Utilise Alt au lieu de Ctrl
          BootKeyboard.press('-');           // Dézoom
          BootKeyboard.releaseAll();
        } else {
          BootKeyboard.press(KEY_LEFT_ALT);  // Utilise Alt au lieu de Ctrl
          BootKeyboard.press('=');           // Zoom
          BootKeyboard.releaseAll();
        }
      }
    }
    lastEncoderPos = newEncoderPos;
  }


  // Gestion de la veille de l'écran
  if (currentTime - lastActivityTime > screenTimeout && screenOn) {
    screenOn = false;
    display.clearDisplay();
    display.display();
  }
}

// ---------- GESTION DES BOUTONS ----------
void handleButtonPress(int buttonIndex) {
  if (!inMainMenu) {         // Si on est en mode actif
    if (currentMode == 0) {  // Mode Windows
      if (buttonIndex == 0) {
        BootKeyboard.press(KEY_LEFT_CTRL);
        BootKeyboard.press(KEY_LEFT_ALT);
        BootKeyboard.press('c');
        BootKeyboard.releaseAll();
      } else if (buttonIndex == 1) {
        BootKeyboard.press(KEY_LEFT_CTRL);
        BootKeyboard.press(KEY_LEFT_ALT);
        BootKeyboard.press('i');
        BootKeyboard.releaseAll();
      } else if (buttonIndex == 2) {
        BootKeyboard.press(KEY_LEFT_CTRL);
        BootKeyboard.press(KEY_LEFT_ALT);
        BootKeyboard.press('d');
        BootKeyboard.releaseAll();
      }
    } else if (currentMode == 1) {  // Mode Stream
      Shortcut s = streamShortcuts[buttonIndex];
      BootKeyboard.press(s.key1);
      BootKeyboard.press(s.key2);
      BootKeyboard.press(s.key3);
      BootKeyboard.releaseAll();

      // Basculer l'état du bouton T2 (Rec/Stop)
      if (buttonIndex == 1) {
        isRecording = !isRecording;
        updateDisplay();
      }
    } else if (currentMode == 2) {  // Mode Davinci Resolve
      Shortcut s = montageShortcuts[buttonIndex];
      BootKeyboard.press(s.key1);
      BootKeyboard.press(s.key2);
      BootKeyboard.press(s.key3);
      BootKeyboard.releaseAll();
    } else if (currentMode == 3) {  // Mode Illustrator
      Shortcut s = illustratorShortcuts[buttonIndex];
      BootKeyboard.press(s.key1);
      BootKeyboard.press(s.key2);
      BootKeyboard.press(s.key3);
      BootKeyboard.releaseAll();
    }
  }
}

// ---------- OUVRIR UNE APPLICATION ----------
void openApplication(const char* appPath) {
  BootKeyboard.press(KEY_LEFT_GUI);  // Touche Windows
  BootKeyboard.press('r');
  BootKeyboard.releaseAll();
  delay(200);
  BootKeyboard.print(appPath);
  delay(200);
  BootKeyboard.press(KEY_RETURN);
  BootKeyboard.releaseAll();
}
