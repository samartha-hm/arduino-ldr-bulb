# Arduino Uno + LDR Sensor Module + IRFZ44N (No External Resistors)

Works with both **3-pin (`VCC`, `GND`, `DO`)** and **4-pin (`VCC`, `GND`, `DO`, `AO`)** LDR sensor modules (the PCB with the blue potentiometer screw). Uses your **IRFZ44N** MOSFET to switch the **negative (`GND`) side** of your LED / DC bulb.

> [!CAUTION]
> **DC loads only** (e.g., 5V / 12V DC bulb or LED module/strip). **Never** connect the IRFZ44N to 110V / 230V AC mains.

---

## 1. Direct Wiring Table

Open [wiring_diagram.html](wiring_diagram.html) in your browser for the full color-coded diagram.

### A. LDR Sensor Module

| Module Pin | Connects To |
|------------|-------------|
| **`VCC`** | Arduino **`5V`** |
| **`GND`** | **Common `GND`** (Arduino **`GND`**) |
| **`AO`** | Arduino **`A0`** *(analog output — leave `DO` unused!)* |

### B. IRFZ44N MOSFET *(facing printed `IRFZ44N` label, legs pointing down)*

| IRFZ44N Pin | Connects To |
|-------------|-------------|
| **Left — Gate (`G`)** | Arduino **`D7`** |
| **Middle — Drain (`D`)** | LED / DC Bulb **Negative (`−`)** |
| **Right — Source (`S`)** | **Common `GND`** (Arduino **`GND`** **+** DC Supply **`−`**) |

### C. Power Supply & Load

| From | To |
|------|----|
| DC Supply **Positive (`+`)** | LED / DC Bulb **Positive (`+`)** |
| DC Supply **Negative (`−`)** | **Common `GND`** (with Arduino `GND` & MOSFET `S`) |

---

## 2. Adjust Sensitivity & Check Serial Monitor

## 2. How It Works

- **Dark (`AO >= 600`):** Cycles **10 seconds ON → 10 seconds OFF**, repeating.
- **Bright (`AO <= 450`):** Turns **OFF immediately** (even mid-cycle).
- **`AO` → `A0` ignores the blue potentiometer screw** — no need to touch it anymore.
- Open **Tools → Serial Monitor** at **`9600` baud** to see smooth live `AO=0..1023` readings.
- Adjust `DARK_THRESHOLD` (`600`) and `BRIGHT_THRESHOLD` (`450`) in `arduino_ldr_bulb.ino` if needed — keep a `100–200` gap between them so it never flickers.

---

## 3. Troubleshooting

| Problem | Fix |
|---------|-----|
| **Works backwards** (ON in light, OFF in dark) | Change `const bool DARK_IS_HIGH = true;` to `false` in `arduino_ldr_bulb.ino` and re-upload. |
| **Never switches** | Turn the blue screw on the LDR module slowly left/right until its onboard LED toggles when you cover the sensor. |
| **Bulb/LED never lights up** | Make sure **Arduino `GND`** and **DC Supply `−`** are connected together (**common ground**) at MOSFET **Source (`S`)**. |
