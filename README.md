Belkin n52ble — Custom Wireless/Wired Keypad (ZMK)

📖 Open the Full Interactive Hardware & ZMK Manual
Custom wireless (BLE) and USB-C ZMK firmware configuration for a Belkin n52te modded with a SuperMini nRF52840 (nice_nano//zmk) and a 3.7V 500mAh LiPo battery, featuring 21 keys, 4 synchronized PWM LEDs, and live key remapping via ZMK Studio.

Hardware Wiring Map (SuperMini nRF52840)

Show Code
Download diagram SVG

Key Hardware Notes

• Battery & Charging: B- connects to LiPo - (internally tied to GND). B+ routes through an SPDT power switch to LiPo +. Leave the backside BOOST jumper open for ≤ 500mAh cells (100mA charge rate).
• PCB 1 Matrix (row2col): Uses existing 1N4148 diodes across 017–106 (leave PCB 1 Pins 9 & 10 empty).
• PCB 1 Backlight Switch: An SPST/SPDT slide switch inline on VCC (+3.3V) manually cuts power to the PCB 1 main backlight LEDs without affecting the 3 layer indicator LEDs.
• 3.3V Slim Layer LEDs: Wired to 107 (Layer 0), 102 (Layer 1), and 101 (Layer 2) with a 330Ω current-limiting resistor on each LED's + leg.

Repository File Structure

Show Code
Download diagram SVG

Keymap & Power Behavior

• Layer 0 (Gaming — LED 1 on 107):
	• Matrix: Tab, Q, W, E, R / LShift, A, S, D, F / LCtrl, Z, X, C
	• Thumb & Extras: D-Pad Arrows, BTN5 (111) = Hold Layer 1, Scroll Wheel Button (009) = &mkp MB3, Button 15 (010) = Space, Scroll = Mouse Scroll Down/Up
• Layer 1 (Function — LED 2 on 102):
	• Matrix: Esc, 1–4 / Tab, 5–8 / LAlt, G, V, B
	• Thumb & Extras: D-Pad = &bt BT_PRV (Up), &bt BT_CLR (Left), &bt BT_NXT (Down), Enter (Right); Scroll Wheel Button (009) = &studio_unlock; Button 15 (010) = &trans; Scroll = Synced Brightness +/- (5% increments) across PCB 1 and the active Layer LED
• Idle & Deep Sleep Timers: All 4 PWM LEDs turn off automatically after 2 minutes and 59 seconds (179,000 ms) of inactivity and wake on keypress; full deep sleep engages at 3 minutes (180,000 ms).
• ZMK Studio Unlock: Connect via USB-C, open ZMK Studio, and hold BTN5 + Scroll Wheel Button (111 + 009).
