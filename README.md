First setup
===========

Hardware:
* Seeed Studio Xiao ESP32S3 Plus
* Raspberry Pi 5
* CO2 monitor (Holtek Semiconductor, Inc. USB-zyTemp)
* USB Type-C plug to Type-A socket

```
mkdir esp && cd esp
git clone -b v5.5 --recursive https://github.com/espressif/esp-idf.git
cd esp-idf
./install.sh esp32s3
```

TODO: Raspberry Pi 5 UART configuration

* In `/boot/firmware/cmdline.txt`, remove any `console=`, since we are not interested in debugging the Pi itself
* Do we need to call `idf.py set-target esp32s3` before `idf.py build`?

Development flow
================

Start the IDF development environment:
```
source ~/esp/esp-idf/export.sh
```

Build:
```
idf.py build
```

Connect the devkit to Raspberry Pi:
* 5V -> 5V power
* GND -> Ground
* D7, RX -> Pin 8, GPIO 14, TXD
* D6, TX -> Pin 10, GPIO 15, RXD
* D9, GPIO8 -> Pin 12, GPIO 18 (used to trigger ESP32 into bootloader mode)
* D10, GPIO9 -> button (in my case it's touch button breakout)

Flash:
```
idf.py -p /dev/ttyAMA0 flash
```

Watch the output:
```
# Terminal 1
socat -d /dev/ttyAMA0,b115200,raw pty,raw,echo=0,link=/tmp/esp_flash

# Terminal 2
stdbuf -o0 cat /tmp/esp_flash
```

Single-command flow:
```
# Terminal 1
idf.py build && ./reboot_into_bootloader.py && idf.py -p /dev/ttyAMA0 flash && socat -d /dev/ttyAMA0,b115200,raw pty,raw,echo=0,link=/tmp/esp_flash

# Terminal 2 (wait until Done is printed in Terminal 1)
stdbuf -o0 cat /tmp/esp_flash
```
