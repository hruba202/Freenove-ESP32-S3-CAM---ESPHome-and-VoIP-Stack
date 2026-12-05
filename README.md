# Freenove-ESP32-S3-CAM---ESPHome-and-VoIP-Stack
This profile is for the Freenove FNK0085 N8R8 with the camera connected to the original port. It uses the camera pins defined in the provided `board_freenove_esp32-s3-n8r8.yaml`. The `freenove-camera.yaml` file enables the camera in Home Assistant. `freenove-interkom.yaml` adds two-way SIP audio, contact selection, call status display on the LCD,
# Freenove ESP32-S3 CAM v ESPHome a VoIP Stack

Profil je pro Freenove FNK0085 N8R8 s kamerou v původním konektoru. Používá piny kamery z dodaného `board_freenove_esp32-s3-n8r8.yaml`. `freenove-camera.yaml` zpřístupní kameru v Home Assistantu. `freenove-interkom.yaml` přidá obousměrný SIP zvuk, výběr kontaktů, stav hovoru na LCD a náhled kamery kontaktu přes HA.

## Zapojení interkomu/Intercom Connection

Displej odpovídá externímu ST7789V 240 × 240 bez CS. Audio profil počítá s digitálním INMP441 a zesilovačem MAX98357A./The display corresponds to an external ST7789V 240 × 240 without CS. The audio profile is designed for a digital INMP441 and a MAX98357A amplifier.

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
Connect the GND of all modules. The speaker should be connected between the SPK+ and SPK− terminals of the amplifier. GPIO38–40 are shared with the microSD slot; when using this configuration, remove the card and do not use the slot. GPIO2 is also connected to the board's status LED. GPIO19/20 are reserved for USB, and GPIO43/44 for UART.
## ESPHome a Home Assistant

1. Zkopíruj oba YAMLy a složky `components` a `support` do stejné složky ESPHome. Použij ESPHome 2026.10 nebo novější. Do existujícího `secrets.yaml` doplň chybějící klíče podle příkladu.
2. Pro první ověření spusť `esphome config freenove-camera.yaml`, nahraj základ a přidej zařízení do integrace ESPHome. Otevři jeho entitu Camera. Oba profily mají stejný název zařízení, takže v Dashboardu používej v danou chvíli jeden z nich.
3. Po ověření modulů a zapojení spusť `esphome config freenove-interkom.yaml` a `esphome compile freenove-interkom.yaml`. Nahraj tento profil na stejné zařízení. V existující kartě VoIP Stack vyber Freenove v režimu ESP mirror. Vyzkoušej hovor z HA i z Freenove a ověř zvuk v obou směrech.
 
 1. Copy both YAML files, along with the `components` and `support` folders, into the same ESPHome directory. Use ESPHome 2026.10 or newer. Add any missing keys to your existing `secrets.yaml` file, following the provided example.
2. For initial verification, run `esphome config freenove-camera.yaml`, flash the base configuration, and add the device to the ESPHome integration. Open its Camera entity. Since both profiles share the same device name, ensure that only one of them is active in the Dashboard at any given time.
3. Once the modules and wiring have been verified, run `esphome config freenove-interkom.yaml` followed by `esphome compile freenove-interkom.yaml`. Flash this profile onto the same device. In the existing VoIP Stack card, select "Freenove" in "ESP mirror" mode. Test calls from both Home Assistant and the Freenove unit, and verify that audio works in both directions.

Port přebírá komponentu `voip_stack`, úpravu `online_image` a pomocné hlavičky z balíčku Waveshare revize 05. Zvuk používá dvě nativní I²S sběrnice ESPHome. Tento profil neposkytuje AFE potlačení ozvěny, Assist ani stream VisionState. Video náhled jde přes Home Assistant, zatímco hovor využívá SIP/RTP.

This port incorporates the `voip_stack` component, the `online_image` modification, and auxiliary headers from the Waveshare revision 05 package. Audio utilizes two native ESPHome I²S buses. This profile does not provide AFE echo cancellation, Assist, or a VisionState stream. The video preview is routed through Home Assistant, while calls utilize SIP/RTP.
- [Dokumentace Freenove FNK0085](https://docs.freenove.com/projects/fnk0085/en/latest/)
- [VoIP Stack pro Home Assistant](https://github.com/n-IA-hane/esphome-intercom/blob/main/docs/USER_GUIDE.md)
