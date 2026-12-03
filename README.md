#   ESP8266 OTATEST (master)
*   Create hotspot = "Redmi 13C";
*    password = "manuprakash";
*    use serial monitor to get the IP address of the ESP8266
*    replace the ip in the platformio.ini (the mobile hotspot may NOT give the same ip again)
#   ota-wifi-ap (branch)
*   changing the wifi-sta to wifi-ap for static ip: 192.168.4.1
*   first time flash with wire
    only then connect laptop's wifi to `ESP8266OTA` password:`ESP8266OTA`
#   master ota-wifo-ap merged to master