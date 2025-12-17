# MacroPad - Projet Arduino 3X1

![Schema](images.readme\Schema.png)
![PCB](images.readme\pcb.png)

**Description :**
Un MacroPad personnalisé avec écran OLED, encodeur rotatif et 3 touches programmables pour différents modes (Bureautique, Stream, Montage).

---

## Fonctionnalités

- **3 modes** : Bureautique, Stream, Montage.
- **Contrôle du volume** (Windows) via l'encodeur rotatif.
- **Raccourcis clavier** pour ouvrir des logiciels (Chrome, Arduino IDE, DaVinci Resolve).
- **Affichage OLED** personnalisable.

---

## Prérequis

- **Matériel** :
  - Arduino Pro Micro (ou compatible).
  - Écran OLED 128x64 (SSD1306).
  - Encodeur rotatif avec bouton.
  - 3 boutons poussoirs.
- **Logiciels** :
  - [IDE Arduino](https://www.arduino.cc/en/software).
  - Bibliothèques requises :
    - `Adafruit_SSD1306` (pour l'OLED).
    - `Encoder` (pour l'encodeur rotatif).
    - `HID-Project` (pour les raccourcis clavier).

---

## Installation

1. **Cloner le dépôt** :
   ```bash
   git clone https://github.com/ton-utilisateur/MacroPad-Projet.git
   ```

## MAJ repo

1. git status
2. git add .
3. git commit -m "Description claire des modifications apportées"
4. git push origin main
