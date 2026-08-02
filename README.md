# ESP-SmartIPlant

<img width="2221" height="2082" alt="20260801_175325" src="https://github.com/user-attachments/assets/afd91443-95ff-4e3c-b638-c0a326112822" />

Projet de système d'arrosage pour plantes d'intérieur composé d'une cuve de réserve d'eau qui alimente un bac recevant la ou les plantes a arroser.
La commande se fait en local avec 3 commandes par clavier type touch, à savoir sélection mode Auto ON ou OFF qui met en route la pompe de transfert si le niveau d'eau côté bac plant est trop bas. Le niveau de la cuve réserve ainsi que l'état du système est visible sur un écran Oled SH1106. Il est aussi possible de lancer l'arrosage en local, ceci forcera le système à sortir du mode Auto ON. Toute action en local sera notifiée sur le Bot Télégram et affichera les notifications sur le smartphone.
Sur le smartphone il sera possible de sélectionner le mode Auto ON ou OFF qui indiquera en retour la prise en compte de la commande et affichera le niveau de la réserve. Une notification sera aussi envoyée à chaque mise en route de la pompe d'arrosage. De plus sur la smartphone il y à la possibilité de demander une photo pour vérifier l'état des plantes a entretenir.

Le système est composé d'un ESP32, Oled SH1106, clavier touch type TTP223, sensor type Sol moisure capacitive et d'une mini pompe bruchless. L'option photo est assurée par un ESP32-CAM qui envoie une photo à chaque redémarrage et se met en mode deep sleep après l'envoi de la photo au Bot Télégram. L'ordre de prise photo demandé depuis le smartphone et exécuté par l'ESP32 système qui en voir un ordre de réveil à l'ESP32-CAM sur un broche RCT Wackup. Donc l'ESP32-CAM sort du mode deep sleep uniquement pour l'envoi d'une photo puis retourne en deep sleep.

<img width="2268" height="4032" alt="20260801_175524" src="https://github.com/user-attachments/assets/aeed209c-40d8-4ab7-90d8-49561630eb52" />

La partie ESP32-CAM est totalement inspirée du formidable site Random Nerd Tutorials.
https://randomnerdtutorials.com/esp32-cam-pir-motion-detector-photo-capture/
et
https://randomnerdtutorials.com/telegram-esp32-cam-photo-arduino/
.







