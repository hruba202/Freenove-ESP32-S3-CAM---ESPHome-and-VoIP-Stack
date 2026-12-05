# Freenove ESP32-S3 CAM v ESPHome a VoIP Stack

Profil je pro Freenove FNK0085 N8R8 s kamerou v původním konektoru. Používá piny kamery z dodaného `board_freenove_esp32-s3-n8r8.yaml`. `freenove-camera.yaml` zpřístupní kameru v Home Assistantu. `freenove-interkom.yaml` přidá obousměrný SIP zvuk, výběr kontaktů, stav hovoru na LCD a náhled kamery kontaktu přes HA.

## Zapojení interkomu

Displej odpovídá externímu ST7789V 240 × 240 bez CS z předchozího Waveshare projektu. Audio profil počítá s digitálním INMP441 a zesilovačem MAX98357A. Waveshare Audio Board má ES7210 a ES8311 na vlastní desce. Pokud tvůj mikrofon používá ES7210 nebo má jiné označení, audio profil potřebuje úpravu podle modulu.

| Modul | Signál | Freenove |
| --- | --- | --- |
| INMP441 | SCK / BCLK | GPIO38 |
| INMP441 | WS / LRCLK | GPIO39 |
| INMP441 | SD / DOUT | GPIO40 |
| INMP441 | L/R a VDD | 3V3, pravý kanál |
| MAX98357A | BCLK | GPIO42 |
| MAX98357A | LRC / WS | GPIO41 |
| MAX98357A | DIN | GPIO1 |
| MAX98357A | VIN a SD/EN | VIN dle modulu, SD/EN v povoleném stavu dle modulu |
| ST7789V | SCL / CLK | GPIO47 |
| ST7789V | SDA / DIN | GPIO21 |
| ST7789V | DC | GPIO14 |
| ST7789V | RST | GPIO2 |
| ST7789V | VCC a BL | 3V3 podle modulu |

Propoj GND všech modulů. Reproduktor patří mezi SPK+ a SPK− zesilovače. GPIO38–40 sdílí slot microSD. Při tomto zapojení vyjmi kartu a slot nepoužívej. GPIO2 je také připojený ke stavové LED desky. GPIO19/20 zůstávají pro USB a GPIO43/44 pro UART.

## ESPHome a Home Assistant

1. Zkopíruj oba YAMLy a složky `components` a `support` do stejné složky ESPHome. Použij ESPHome 2026.10 nebo novější. Do existujícího `secrets.yaml` doplň chybějící klíče podle příkladu.
2. Pro první ověření spusť `esphome config freenove-camera.yaml`, nahraj základ a přidej zařízení do integrace ESPHome. Otevři jeho entitu Camera. Oba profily mají stejný název zařízení, takže v Dashboardu používej v danou chvíli jeden z nich.
3. Po ověření modulů a zapojení spusť `esphome config freenove-interkom.yaml` a `esphome compile freenove-interkom.yaml`. Nahraj tento profil na stejné zařízení. V existující kartě VoIP Stack vyber Freenove v režimu ESP mirror. Vyzkoušej hovor z HA i z Freenove a ověř zvuk v obou směrech.
4. Pro LCD náhled připoj ke kontaktu v telefonním seznamu jeho HA entitu kamery. Projekt přebírá z Waveshare atribut `roster_json` na `sensor.voip_phonebook` a pole `metadata.camera_entity_id`. Obraz načítá z HA pomocí `/api/camera_proxy`. Stejným způsobem může Waveshare zobrazit kameru Freenove po přiřazení její entity ke kontaktu. `ha_url` zadej bez koncového lomítka. Přepínač **Interkom nahled kamery** ovládá stahování obrazu.

Port přebírá komponentu `voip_stack`, úpravu `online_image` a pomocné hlavičky z balíčku Waveshare revize 05. Zvuk používá dvě nativní I²S sběrnice ESPHome. Tento profil neposkytuje AFE potlačení ozvěny, Assist ani stream VisionState. Video náhled jde přes Home Assistant, zatímco hovor využívá SIP/RTP.

Zapojení je návrh pro uvedené moduly. Kompilace v ESPHome a ověření na fyzické desce zatím neproběhly.

- [Dokumentace Freenove FNK0085](https://docs.freenove.com/projects/fnk0085/en/latest/)
- [VoIP Stack pro Home Assistant](https://github.com/n-IA-hane/esphome-intercom/blob/main/docs/USER_GUIDE.md)
