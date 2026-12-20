# Wiring Guide — 74LS164 Reflex Game

## Components

* Arduino (Uno / Nano / compatible 5V board)
* 74LS164 8-bit serial-in, parallel-out shift register (14-pin DIP)
* 4x indicator LEDs (sequence lamps)
* 3x result LEDs (Red, Green, Blue) or 1x common-cathode RGB LED
* 7x current-limiting resistors (`220 Ω`–`470 Ω`, one per LED)
* 1x momentary push button
* Optional: `0.1 µF` decoupling capacitor across 74LS164 `Vcc` (pin `14`) and `GND` (pin `7`)

## Arduino Pin Mapping

| Arduino Pin | Constant | Connected To | Notes |
| :--- | :--- | :--- | :--- |
| `D2` | `DATA_PIN` | 74LS164 Pin `1` (`INPUT A`) | Serial data input |
| `D3` | `GREEN_PIN` | Green LED anode (via resistor) → `GND` | Good (`<= 200 ms`) |
| `D4` | `BLUE_PIN` | Blue LED anode (via resistor) → `GND` | Mediocre (`201–265 ms`) |
| `D5` | `RED_PIN` | Red LED anode (via resistor) → `GND` | Bad (`> 265 ms` or false start) |
| `D6` | `CLOCK_PIN` | 74LS164 Pin `8` (`CLK`) | Shifts on rising edge |
| `D7` | `BUTTON_PIN` | One side of push button | Other side to `GND` (`INPUT_PULLUP`) |
| `D8` | `CLEAR_PIN` | 74LS164 Pin `9` (`CLR` bar) | Active-low clear |
| `A0` | — | Leave unconnected | Floating pin used for `randomSeed()` |

## 74LS164 Connections (14-Pin DIP)

| 74LS164 Pin | Function | Connection |
| :--- | :--- | :--- |
| `1` (`INPUT A`) | Serial data input A | Arduino `D2` (`DATA_PIN`) |
| `2` (`INPUT B`) | Serial data input B | `5V` (tied high so `A && B` follows `INPUT A`) |
| `3` (`QA`) | Lamp 1 output | LED 1 anode (via resistor) → `GND` |
| `4` (`QB`) | Lamp 2 output | LED 2 anode (via resistor) → `GND` |
| `5` (`QC`) | Lamp 3 output | LED 3 anode (via resistor) → `GND` |
| `6` (`QD`) | Lamp 4 output | LED 4 anode (via resistor) → `GND` |
| `7` (`GND`) | Ground | Arduino `GND` |
| `8` (`CLK`) | Clock input | Arduino `D6` (`CLOCK_PIN`) |
| `9` (`CLR` bar) | Active-low clear | Arduino `D8` (`CLEAR_PIN`) |
| `10–13` (`QE`–`QH`) | Unused outputs | Leave unconnected |
| `14` (`Vcc`) | Supply voltage | Arduino `5V` |

## Notes & Gotchas

* **One resistor per LED:** Give each of the 4 sequence LEDs and 3 result LEDs its own resistor to prevent uneven brightness as lamps light up.
* **No latch pin:** The 74LS164 updates its outputs immediately on every rising edge of `CLK`.
* **Keep `INPUT B` tied to `5V`:** `INPUT A` and `INPUT B` are internally ANDed; leaving `INPUT B` floating can cause `0`s to shift in.
* **Active-low button:** Wired between `D7` and `GND` with `INPUT_PULLUP`, so unpressed reads `HIGH` and pressed reads `LOW`. On a 4-pin tactile button, connect to opposite sides (left pair vs. right pair).
* **Common-cathode RGB:** If using a single 4-pin RGB LED for the result indicator, connect the common cathode (longest leg) to `GND` (not `5V`).