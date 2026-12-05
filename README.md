# stm32-bare-metal-button-input

Bare-metal STM32F411CE button input and GPIO output control using direct register manipulation (no HAL, no CMSIS).

## Target Hardware
- **MCU / Board**: `STM32F411CE` ("Black Pill")
- **Pins used by `Src/main.c`**:
  - `PA0`: configured as digital input with internal pull-up enabled (used as the user button input on the common Black Pill board — check your own board's schematic)
  - `PC13`: configured as general-purpose digital output (connected to the onboard LED, active-low on the common Black Pill board — check your own board's schematic)

## Register Configuration (`Src/main.c`)
| Register | Address | What `main.c` Does |
| :--- | :--- | :--- |
| `RCC_AHB1ENR` | `0x40023830` | Sets bits `0` (`GPIOAEN`) and `2` (`GPIOCEN`) to enable the `GPIOA` and `GPIOC` peripheral clocks. |
| `GPIOC_MODER` | `0x40020800` | Clears bits `[27:26]` and sets bit `26` (`01`) to configure `PC13` as a general-purpose output. |
| `GPIOA_MODER` | `0x40020000` | Clears bits `[1:0]` (`00`) to configure `PA0` as a digital input. |
| `GPIOA_PUPDR` | `0x4002000C` | Clears bits `[1:0]` and sets bit `0` (`01`) to enable the internal pull-up resistor on `PA0`. |
| `GPIOA_IDR` | `0x40020010` | Polls bit `0` (`IDR0`) in the `while (1)` loop to read the logic level on `PA0`. |
| `GPIOC_ODR` | `0x40020814` | Sets bit `13` (`ODR13 = 1`) when `PA0` reads HIGH, and clears bit `13` (`ODR13 = 0`) when `PA0` reads LOW. |

## Expected Behavior
- When `PA0` reads **HIGH** (internal pull-up active / button released on the common Black Pill board — check your own board's schematic), `main.c` drives `PC13` **HIGH** (`ODR13 = 1`, which turns the LED **OFF** if wired active-low).
- When `PA0` reads **LOW** (pulled to ground / button pressed on the common Black Pill board — check your own board's schematic), `main.c` drives `PC13` **LOW** (`ODR13 = 0`, which turns the LED **ON** if wired active-low).

## Build & Flash with STM32CubeIDE
1. Open **STM32CubeIDE**.
2. Go to **File → Open Projects from File System...** (or **Import → Existing Projects into Workspace**), select this repository directory, and click **Finish**.
3. Click **Project → Build Project** (builds the `Debug` configuration).
4. Connect your ST-Link programmer to the board and click **Run → Debug** (or **Run → Run**) to flash `Debug/STM32_button_LED.elf`.
