# Guide d'Installation et de Déploiement - Système ESP32

Ce document technique détaille la procédure complète pour configurer l'environnement de développement, assembler le matériel et déployer le firmware sur le microcontrôleur ESP32.

---

## Table des Matières
1. [Prérequis Matériels](#1-prérequis-matériels)
2. [Installation des Pilotes & Logiciels](#2-installation-des-pilotes--logiciels)
3. [Configuration du Projet](#3-configuration-du-projet)
4. [Câblage du Système](#4-câblage-du-système)
    - [Écran OLED (Affichage)](#41-écran-oled-i2c)
    - [Capteur DHT22 (Température/Humidité)](#42-capteur-dht22)
    - [Capteur SGP30 (Qualité de l'Air)](#43-capteur-sgp30)
5. [Compilation et Téléversement](#5-compilation-et-téléversement)
6. [Dépannage (FAQ)](#6-dépannage)

---

## 1. Prérequis Matériels

Avant de commencer, assurez-vous de disposer des éléments suivants :
* **Microcontrôleur :** ESP32 
* **Câble :** USB-C ou Micro-USB (doit supporter le transfert de données).
* **Capteurs :** DHT22, SGP30.
* **Affichage :** Écran OLED SSD1306 (I2C).
* **Divers :** Breadboard, câbles Dupont, Résistances (si capteurs nus).

---

## 2. Installation des Pilotes & Logiciels

### Étape A : Driver USB (CP210x)
Le pont UART permet à l'ordinateur de dialoguer avec l'ESP32.
**IMPORTANT :** Si cette étape est ignorée, l'ESP32 ne sera pas détecté.

1.  Téléchargez le pilote **CP210x Universal Windows Driver** : [Lien Officiel Silicon Labs](https://www.silabs.com/software-and-tools/usb-to-uart-bridge-vcp-drivers?tab=downloads).
2.  Décompressez l'archive `.zip`.
3.  Exécutez l'installateur `x64` (pour Windows 64-bits).
4.  **Redémarrez impérativement votre ordinateur.**

### Étape B : Visual Studio Code (IDE)
L'éditeur de code utilisé pour le projet.
1.  Téléchargez et installez VS Code : [code.visualstudio.com](https://code.visualstudio.com/).

### Étape C : Extension PlatformIO
L'environnement de gestion IoT intégré à VS Code.
1.  Ouvrez VS Code.
2.  Allez dans l'onglet **Extensions** (raccourci `Ctrl+Shift+X`).
3.  Cherchez `PlatformIO IDE` et cliquez sur **Install**.
4.  Attendez la fin de l'installation (message "PlatformIO Core Installed") et relancez VS Code.

---

## 3. Configuration du Projet

1.  Récupérez le dossier du projet (décompressez le `.zip` si nécessaire).
2.  Dans VS Code, allez dans le menu **File** > **Open Folder...**
3.  Sélectionnez le dossier contenant le fichier `platformio.ini`.
4.  Laissez PlatformIO télécharger les bibliothèques automatiquement.

---

## 4. Câblage du Système

**ATTENTION :** Tous les composants doivent être alimentés en **3.3V** (Pin 3V3). L'utilisation du 5V peut endommager définitivement le SGP30 et l'ESP32.

### 4.1 Écran OLED (I2C)
L'interface visuelle du système.

| Pin OLED | ESP32 | Fonction |
| :--- | :--- | :--- |
| **GND** | GND | Masse |
| **VCC** | 3V3 | Alimentation |
| **SDA** | GPIO 8 | Données I2C |
| **SCL** | GPIO 9 | Horloge I2C |

![Schéma de branchement OLED](./images/ecran.png)

---

### 4.2 Capteur DHT22
Mesure de la température et de l'humidité relative.

| Pin DHT22 | ESP32 | Fonction |
| :--- | :--- | :--- |
| **Pin 1 (+)** | 3V3 | Alimentation |
| **Pin 2 (Out)**| GPIO 4 | Données |
| **Pin 4 (-)** | GND | Masse |

> *Note : Si vous utilisez un DHT22 nu (4 broches), ajoutez une résistance de 10kΩ entre le Pin 1 et le Pin 2.*

![Schéma de branchement DHT](./images/dht.png)

---

### 4.3 Capteur SGP30
Analyse de la qualité de l'air (CO2 et COV). Ce capteur partage le bus I2C avec l'écran.

| Pin SGP30 | ESP32 | Fonction |
| :--- | :--- | :--- |
| **GND** | GND | Masse |
| **VCC** | 3V3 | Alimentation |
| **SDA** | GPIO 8 | Données (Commun avec OLED) |
| **SCL** | GPIO 9 | Horloge (Commun avec OLED) |

> **Configuration Bus I2C :** Le SGP30 et l'OLED sont branchés **en parallèle** sur les broches 8 et 9.

![Schéma de branchement SGP30](./images/sgp30.png)

---

## 5. Compilation et Téléversement

Les contrôles se situent dans la barre d'état bleue en bas de la fenêtre VS Code :

1.  Branchez l'ESP32 en USB.
2.  Cliquez sur **Build** (✓) pour vérifier le code.
3.  Cliquez sur **Upload** (→) pour envoyer le programme.
4.  Cliquez sur **Serial Monitor** (🔌) pour voir les mesures en direct.

**Indicateur de succès :** Le terminal affichera `[SUCCESS]` en vert à la fin du processus.

---

## 6. Dépannage

| Problème | Solution probable |
| :--- | :--- |
| **"Upload Failed" / Port introuvable** | Vérifiez le câble USB (testez-en un autre). Réinstallez le driver CP210x. Vérifiez que le port COM n'est pas utilisé par un autre logiciel. |
| **Écran noir / Pas d'affichage** | Vérifiez les branchements SDA/SCL. Assurez-vous d'avoir défini la bonne adresse I2C (souvent 0x3C) dans le code. |
| **SGP30 non détecté** | Vérifiez que SDA et SCL sont bien partagés avec l'écran. Le SGP30 est très sensible aux mauvais contacts sur la breadboard. |
| **Valeurs DHT à "NaN"** | Le capteur est mal branché ou défectueux. Vérifiez la résistance de pull-up (si DHT nu). |