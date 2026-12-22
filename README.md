# CMSDK GPIO Driver

A standalone C-based CMSDK GPIO driver for ARM Cortex-M4F, featuring memory-mapped peripheral access, modular driver APIs, automated testing, ARM GCC cross-compilation, and Renode-based virtual hardware simulation.

## Project Overview

This project implements a reusable CMSDK General-Purpose Input/Output (GPIO) driver in C for a 16-bit GPIO peripheral.

The driver provides low-level access to GPIO peripheral registers through memory-mapped I/O and supports individual pin configuration, digital output control, input reading, and complete port operations.

The firmware is developed using the ARM GNU Toolchain and GNU Make, with a custom startup assembly file and linker script targeting an ARM Cortex-M4F processor.

Renode is used to execute and verify the firmware on a custom virtual platform containing a Cortex-M4F CPU, memory regions, an NVIC interrupt controller, and a Python-based CMSDK GPIO peripheral model.

The project provides a standalone embedded development workflow without requiring a physical development board.

## Key Features

- Standalone CMSDK GPIO driver implementation in C.
- 16-bit GPIO peripheral support.
- Memory-mapped hardware register access using volatile register definitions.
- GPIO input and output direction configuration.
- Individual GPIO pin HIGH and LOW control.
- GPIO pin toggling and input-state reading.
- Complete 16-bit GPIO port read and write operations.
- Input validation and null-pointer handling.
- ARM Cortex-M4F firmware configuration.
- Custom ARM startup assembly and linker script.
- Automated firmware compilation and linking using GNU Make.
- ARM ELF, BIN, and Intel HEX firmware generation.
- Python-based CMSDK GPIO peripheral simulation.
- Custom Renode virtual hardware platform.
- Automated GPIO driver test suite.
- PowerShell-based Renode launcher with automatic project-path resolution.
- Firmware execution and memory inspection through Renode.

## Technical Specifications

| Category | Specification |
|---|---|
| Programming Language | C (C11) |
| Assembly Language | ARM Thumb |
| Processor Architecture | ARM Cortex-M4F |
| Floating-Point Configuration | FPv4-SP-D16, SoftFP ABI |
| GPIO Peripheral | CMSDK GPIO |
| GPIO Pin Count | 16 |
| GPIO Register Width | 32-bit |
| GPIO Data Width | 16-bit |
| GPIO Base Address | `0x40010000` |
| Flash Memory | 1 MB |
| SRAM | 128 KB |
| Cross-Compiler | ARM GNU Toolchain |
| Build System | GNU Make |
| Linker | GNU LD |
| Binary Utilities | GNU Binutils |
| Simulation Platform | Renode 1.17.1 |
| Peripheral Simulation | Renode Python Peripheral |
| Development Environment | Visual Studio Code |
| Host Operating System | Windows 10/11 |
| Terminal Environment | MSYS2 UCRT64 |

## Project Requirements

### Hardware Requirements

No physical development board or external GPIO hardware is required for the current implementation and simulation workflow.

The project uses a virtual hardware platform with the following configuration:

- ARM Cortex-M4F processor.
- 1 MB virtual flash memory.
- 128 KB virtual SRAM.
- NVIC interrupt controller.
- CMSDK GPIO peripheral at `0x40010000`.

### Software Requirements

Install the following development tools:

| Software | Purpose |
|---|---|
| Windows 10/11 | Host operating system |
| Visual Studio Code | Source code editing |
| MSYS2 UCRT64 | GNU development terminal |
| ARM GNU Toolchain | ARM cross-compilation and binary utilities |
| GNU Make | Build automation |
| Renode 1.17.1 | Firmware execution and peripheral simulation |

The Renode launcher currently expects Renode to be installed at:

`C:\Program Files\Renode\renode.exe`

If Renode is installed elsewhere, update the `$RenodeExe` variable in `scripts/run_renode.ps1`.

### Verified Development Environment

The project was built and simulated using the following environment:

| Tool | Version |
|---|---|
| ARM GCC | 16.2.0 |
| GNU Make | 4.4.1 |
| GNU Binutils | 2.47 |
| GDB Multiarch | 18.1 |
| Renode | 1.17.1 |

The versions above describe the verified development environment; other compatible versions may also work.

### Verify Tool Installation

Open the MSYS2 UCRT64 terminal and execute:

```bash
arm-none-eabi-gcc --version
arm-none-eabi-ld --version
arm-none-eabi-objcopy --version
arm-none-eabi-nm --version
make --version
```

Verify Renode in PowerShell:

```powershell
& "C:\Program Files\Renode\renode.exe" --version
```

## Project Directory Structure

```text
CMSDK_GPIO_Driver/
│
├── .vscode/
│   ├── c_cpp_properties.json
│   ├── settings.json
│   └── tasks.json
│
├── include/
│   └── cmsdk_gpio.h
│
├── linker/
│   └── linker.ld
│
├── renode/
│   ├── cmsdk_gpio.py
│   └── cmsdk_gpio.repl
│
├── scripts/
│   └── run_renode.ps1
│
├── src/
│   ├── cmsdk_gpio.c
│   └── main.c
│
├── startup/
│   └── startup.s
│
├── .gitignore
├── LICENSE
├── Makefile
└── README.md
```

The `build/` directory is generated automatically during compilation and is excluded from version control.

### Directory Description

| Directory/File | Description |
|---|---|
| `include/` | GPIO driver header, register definitions, data types, and API declarations. |
| `src/` | GPIO driver implementation and test application. |
| `startup/` | ARM Cortex-M4F startup assembly and exception vector table. |
| `linker/` | Firmware memory layout and linker configuration. |
| `renode/` | Custom virtual platform description and Python GPIO peripheral model. |
| `scripts/` | PowerShell scripts for project automation and Renode simulation. |
| `.vscode/` | Shared Visual Studio Code workspace configuration. |
| `build/` | Generated firmware images, object files, dependency files, and temporary build files. |
| `Makefile` | Centralized firmware build automation. |
| `.gitignore` | Excludes generated files and local development configuration. |
| `LICENSE` | PolyForm Noncommercial License 1.0.0. |
| `README.md` | Project documentation. |

The repository includes three shared VS Code configuration files: `c_cpp_properties.json`, `settings.json`, and `tasks.json`. Other local workspace files are ignored.

## GPIO Peripheral Register Map

The CMSDK GPIO peripheral is mapped to the following base address:

```text
CMSDK_GPIO_BASE_ADDR = 0x40010000
```

The driver defines the following peripheral register offsets:

| Register | Offset | Description |
|---|---:|---|
| DATA | `0x000` | GPIO data register. Reads output-latch values for output pins and simulated external input levels for input pins. |
| DATAOUT | `0x004` | GPIO output data register. |
| OUTENABLESET | `0x010` | Enable GPIO output drivers. |
| OUTENABLECLR | `0x014` | Disable GPIO output drivers. |
| ALTFUNCSET | `0x018` | Enable alternate functions. |
| ALTFUNCCLR | `0x01C` | Disable alternate functions. |
| INTENSET | `0x020` | Enable GPIO interrupts. |
| INTENCLR | `0x024` | Disable GPIO interrupts. |
| INTTYPESET | `0x028` | Configure interrupt type. |
| INTTYPECLR | `0x02C` | Clear interrupt type configuration. |
| INTPOLSET | `0x030` | Configure interrupt polarity. |
| INTPOLCLR | `0x034` | Clear interrupt polarity configuration. |
| INTSTATUS | `0x038` | Interrupt status register; the simulation model implements write-one-to-clear behavior at this offset. |

All GPIO registers are accessed through a C register structure using volatile 32-bit members to support memory-mapped peripheral access.

The interrupt status/clear behavior described above reflects the project's Python simulation model. Physical hardware register semantics should be checked against the applicable CMSDK reference documentation.

## GPIO Driver API

The driver exposes the following public functions through `include/cmsdk_gpio.h`.

| Function | Return Type | Description |
|---|---|---|
| `CMSDK_GPIO_Init()` | `void` | Initializes the GPIO peripheral. |
| `CMSDK_GPIO_SetDirection()` | `bool` | Configures an individual pin as input or output. |
| `CMSDK_GPIO_SetPin()` | `bool` | Sets an output pin HIGH. |
| `CMSDK_GPIO_ClearPin()` | `bool` | Sets an output pin LOW. |
| `CMSDK_GPIO_TogglePin()` | `bool` | Toggles an output pin state. |
| `CMSDK_GPIO_ReadPin()` | `CMSDK_GPIO_State` | Reads an individual GPIO pin state. |
| `CMSDK_GPIO_WritePort()` | `void` | Writes a 16-bit value to the GPIO output port. |
| `CMSDK_GPIO_ReadPort()` | `uint16_t` | Reads the 16-bit GPIO input port. |

### GPIO Data Types

The driver defines enumerations for GPIO direction and pin state.

**GPIO Direction**

- `CMSDK_GPIO_INPUT`
- `CMSDK_GPIO_OUTPUT`

**GPIO State**

- `CMSDK_GPIO_LOW`
- `CMSDK_GPIO_HIGH`

The Boolean-returning configuration and pin-control functions report whether their requested operation was accepted. Invalid pin numbers, invalid direction values, and null peripheral pointers are handled through input validation.

`CMSDK_GPIO_ReadPin()` returns `CMSDK_GPIO_LOW` when given an invalid pin or null pointer. Consequently, its return value alone cannot distinguish an invalid request from a valid LOW input.

## Firmware Memory Configuration

The linker script defines the following memory regions:

| Memory Region | Start Address | Size |
|---|---|---:|
| Flash | `0x00000000` | 1 MB |
| SRAM | `0x20000000` | 128 KB |

The initial stack pointer is configured at:

```text
0x20020000
```

The startup assembly provides the initial stack pointer, reset handler, and core exception handlers.

The firmware is linked with its vector table at the beginning of flash memory. The current startup implementation is intended for the GPIO polling and functional tests; external GPIO interrupt handling is not implemented.

## Building the Firmware

### 1. Open MSYS2 UCRT64

Navigate to the directory where you cloned the repository.

For example:

```bash
cd /d/path/to/CMSDK_GPIO_Driver
```

Replace the example path with your actual repository location.

### 2. Clean Previous Build Artifacts

```bash
make clean
```

This removes the generated `build/` directory. The Makefile recreates it during the next build.

### 3. Compile the Firmware

```bash
make
```

The Makefile performs the following operations:

1. Compiles `src/cmsdk_gpio.c`.
2. Compiles `src/main.c`.
3. Assembles `startup/startup.s`.
4. Links the object files using `linker/linker.ld`.
5. Generates the ELF firmware image.
6. Generates the raw binary image.
7. Generates the Intel HEX image.

Compilation uses the following target configuration:

```text
-mcpu=cortex-m4
-mthumb
-mfpu=fpv4-sp-d16
-mfloat-abi=softfp
-std=c11
-Wall
-Wextra
-Werror
```

The build also uses dependency generation and project-local temporary files.

### 4. Inspect the Generated Firmware

```bash
ls -lh build/
```

The main firmware outputs are:

| File | Description |
|---|---|
| `cmsdk_gpio.elf` | Executable firmware image containing debugging symbols. |
| `cmsdk_gpio.bin` | Raw binary firmware image. |
| `cmsdk_gpio.hex` | Intel HEX firmware image. |
| `cmsdk_gpio.map` | Linker memory map. |

The build directory also contains generated object files, dependency files, and a temporary directory used during compilation.

### 5. Additional Make Targets

| Command | Description |
|---|---|
| `make` | Builds all firmware outputs. |
| `make all` | Builds all firmware outputs. |
| `make firmware` | Builds the firmware. |
| `make elf` | Displays ELF sections and memory layout. |
| `make bin` | Generates the binary image. |
| `make hex` | Generates the Intel HEX image. |
| `make size` | Displays firmware memory usage. |
| `make disassemble` | Generates a firmware disassembly. |
| `make clean` | Removes generated build artifacts. |
| `make help` | Displays available Make targets. |

## Renode Virtual Hardware Platform

The project uses a custom Renode platform rather than relying on an assumed built-in CMSDK GPIO model.

The virtual platform consists of:

- ARM Cortex-M4F CPU.
- Flash memory mapped at `0x00000000`.
- SRAM mapped at `0x20000000`.
- NVIC interrupt controller.
- Python-based CMSDK GPIO peripheral at `0x40010000`.

### Peripheral Simulation

The GPIO peripheral is implemented in:

```text
renode/cmsdk_gpio.py
```

The platform configuration is defined in:

```text
renode/cmsdk_gpio.repl
```

The Python model maintains the simulated GPIO data, output-enable configuration, alternate-function configuration, and interrupt-related register state.

The DATA register combines the output latch and simulated external input according to the configured GPIO directions.

**Current simulation limitations:**

- External input is initialized LOW and cannot currently be changed through a dedicated test-control interface.
- GPIO interrupt registers are modeled, but interrupt signaling and handling are not implemented.
- Alternate-function register state is stored, but alternate peripheral functionality is not simulated.
- The model is intended for functional driver testing and is not cycle-accurate hardware simulation.

### Renode Platform Path Configuration

The committed `renode/cmsdk_gpio.repl` uses a relative Python peripheral filename:

```text
filename: "cmsdk_gpio.py"
```

The PowerShell launcher generates a temporary platform description containing the absolute path to the Python peripheral model.

This avoids hardcoding a machine-specific project directory into the committed platform configuration and allows the repository to be cloned into different directory locations.

## Running the Firmware in Renode

After successfully building the firmware, use the included PowerShell launcher to start the virtual platform.

### 1. Open PowerShell

Navigate to the project root:

```powershell
cd "path\to\CMSDK_GPIO_Driver"
```

Replace the example path with your actual repository location.

### 2. Launch Renode

Execute:

```powershell
.\scripts\run_renode.ps1
```

The launcher automatically:

1. Resolves the project root using the script's location.
2. Validates the Renode executable, platform description, Python peripheral model, and firmware ELF.
3. Generates a temporary platform description with the correct absolute Python model path.
4. Starts Renode in console mode.
5. Creates the virtual machine.
6. Loads the platform description.
7. Loads the firmware ELF.
8. Removes the temporary platform description when Renode exits.

The launcher expects the firmware to have already been built.

### 3. Start Firmware Execution

At the Renode monitor, execute:

```text
start
```

The firmware executes the automated GPIO test suite and subsequently enters an infinite loop.

### 4. Inspect GPIO Registers

The simulated GPIO registers can be inspected using Renode memory-read commands:

```text
sysbus ReadDoubleWord 0x40010000
sysbus ReadDoubleWord 0x40010004
```

These commands read:

- `0x40010000`: GPIO DATA register.
- `0x40010004`: GPIO DATAOUT register.

Other useful Renode commands:

| Command | Description |
|---|---|
| `start` | Starts firmware execution. |
| `pause` | Pauses firmware execution. |
| `machine Reset` | Resets the virtual machine. |
| `sysbus ReadDoubleWord <address>` | Reads a 32-bit memory-mapped register. |
| `quit` | Exits Renode. |

The launcher removes the generated `build/cmsdk_gpio.generated.repl` file after Renode exits.

## Automated GPIO Test Suite

The project includes an automated test application in `src/main.c`.

The test suite validates GPIO initialization, direction configuration, pin operations, port-level operations, input reading, invalid arguments, and null-pointer handling.

### Test Coverage

| Test Group | Test Checks |
|---|---:|
| GPIO Initialization | 6 |
| Output Direction Configuration | 32 |
| GPIO Set Pin | 32 |
| GPIO Clear Pin | 32 |
| GPIO Toggle Pin | 64 |
| GPIO Port Write/Read | 10 |
| Input Direction Configuration | 32 |
| GPIO Input Read | 17 |
| Invalid Pin and Direction Handling | 7 |
| Null Pointer Handling | 6 |
| **Total** | **238** |

### Test Result Variables

The test application exposes global variables that can be inspected through Renode:

| Variable | Description |
|---|---|
| `gpio_test_result` | Overall test result. |
| `gpio_test_status` | Overall test execution status. |
| `gpio_tests_total` | Total number of test checks. |
| `gpio_tests_passed` | Number of successful test checks. |
| `gpio_tests_failed` | Number of failed test checks. |
| `gpio_last_expected` | Expected value of the most recent test check. |
| `gpio_last_actual` | Actual value of the most recent test check. |
| `gpio_failure_code` | Failure identifier, if applicable. |

Find their addresses using ARM GNU Binutils:

```bash
arm-none-eabi-nm -n build/cmsdk_gpio.elf | grep gpio_
```

Read the corresponding SRAM addresses using `sysbus ReadDoubleWord` in the Renode monitor.

### Verified Simulation Results

The firmware was successfully compiled using ARM GCC and executed using Renode 1.17.1.

The following results were observed during the completed clean-build simulation:

| Test Metric | Observed Result |
|---|---:|
| Total Test Checks | 238 |
| Passed Test Checks | 238 |
| Failed Test Checks | 0 |
| Test Status | 2 (PASSED) |
| Failure Code | 0 |
| Test Pass Rate | 100% |

**Verification Result: 238/238 test checks passed successfully.**

### GPIO Test Result Memory Inspection

The following SRAM values were observed after test execution:

| Variable | SRAM Address | Observed Value |
|---|---|---:|
| `gpio_test_result` | `0x20000000` | `0x000000EE` (238) |
| `gpio_test_status` | `0x20000004` | `0x00000002` (2) |
| `gpio_tests_total` | `0x20000008` | `0x000000EE` (238) |
| `gpio_tests_passed` | `0x2000000C` | `0x000000EE` (238) |
| `gpio_tests_failed` | `0x20000010` | `0x00000000` (0) |
| `gpio_failure_code` | `0x2000001C` | `0x00000000` (0) |

These values were confirmed through Renode memory inspection.

**Verification Scope:** These results establish successful execution against the project's Python-based Renode GPIO model. They do not independently establish compatibility with physical CMSDK GPIO hardware.

## Build and Simulation Workflow

```mermaid
flowchart TD
    A[Visual Studio Code] --> B[C GPIO Driver]
    B --> C[GPIO Test Suite]
    C --> D[ARM GNU Toolchain]
    D --> E[GNU Make]
    E --> F[Firmware ELF / BIN / HEX]
    F --> G[PowerShell Renode Launcher]
    G --> H[Renode Virtual Platform]
    H --> I[Cortex-M4F CPU]
    H --> J[CMSDK GPIO Python Model]
    I --> K[GPIO Test Execution]
    J --> K
    K --> L[238 / 238 Tests Passed]
```

## Limitations and Future Improvements

The current implementation focuses on basic GPIO functionality and software-level verification.

Potential future enhancements include:

- Verification of GPIO register semantics against the official CMSDK hardware specification.
- Configurable external GPIO input simulation.
- GPIO interrupt configuration and interrupt handling.
- External interrupt vector-table expansion.
- Additional boundary-condition and peripheral tests.
- Hardware validation on a physical ARM development board.
- Debugging through a GDB-connected Renode session.

## License

Copyright (c) 2026 Syed Zakria Ibrahim

This project is licensed under the **PolyForm Noncommercial License 1.0.0**.

The license permits use, modification, and distribution for permitted noncommercial purposes, subject to its terms and conditions. It also defines permitted uses for certain noncommercial organizations, including educational institutions, charitable organizations, public research organizations, and specified public-interest organizations, regardless of funding source.

Uses outside the purposes permitted by the license require separate permission from the copyright holder.

See the [LICENSE](LICENSE) file or the [PolyForm Noncommercial License 1.0.0](https://polyformproject.org/licenses/noncommercial/1.0.0) for the complete license terms.

---

## Author

**Syed Zakria Ibrahim**<br>
*Software Engineer | Embedded Systems & Digital Design*

**Experience**<br>
*3+ Years of Professional Engineering Experience*

**Technical Expertise**<br>
*Embedded Systems | Firmware Development | System-on-Chip (SoC) Architecture & Design | Linux Kernel & Device Driver Development | FPGA & RTL Design | Computer Networking | Hardware–Software Co-Design & Integration*

**Education**<br>
*B.Sc. in Electrical Engineering, University of Engineering and Technology (UET), Lahore - 2023*

**GitHub:** [zakriax](https://github.com/zakriax)<br>
**LinkedIn:** [Syed Zakria Ibrahim](https://www.linkedin.com/in/syed-zakria-ibrahim-b36b42195/)<br>
**Email:** [zakria.ibrahim.official@gmail.com](mailto:zakria.ibrahim.official@gmail.com)

---

*Developed using C, ARM GNU Toolchain, GNU Make, and Renode.*
