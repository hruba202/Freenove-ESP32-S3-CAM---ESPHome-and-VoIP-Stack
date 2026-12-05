# Původ lokální kopie online_image

ESPHome 2026.10.0, původní soubory z instalace `.venv-2026.10/Lib/site-packages/esphome/components/online_image`.
Upstream: https://github.com/esphome/esphome/tree/2026.10.0/esphome/components/online_image
Původní licence přiložena v LICENSE, převzata z metadat stejné instalace ESPHome.

Jediná funkční úprava: pole `last_http_status_`, jeho veřejný getter a zaznamenání
stavu HTTP před voláním původní chybové obsluhy. Při zahájení požadavku se nastaví -1.
Původní schema YAML, dekodér, přenos a zpracování chyb zůstávají nezměněny.
Důvod: původní callback `on_error` neposkytuje status HTTP. Potřebujeme odlišit
přechodný výpadek od 401/403 bez dalšího autentizačního HTTP požadavku.
Nepřidává se logování hlaviček ani tokenu. SHA256 distribuovaných souborů je v COMPLETE-SOURCE.json.
