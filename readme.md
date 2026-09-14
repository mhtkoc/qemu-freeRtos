# FreeRTOS on QEMU (ARM Cortex-M4)

A bare-metal FreeRTOS project designed to compile and run on an **ARM Cortex-M4** target using **QEMU** emulation (`mps2-an386` board).

---

## Table of Contents
- [Project Overview](#project-overview)
- [Requirements & Prerequisites](#requirements--prerequisites)
  - [Windows (via MSYS2 / Chocolatey / Scoop)](#windows)
  - [Linux (Debian / Ubuntu)](#linux-debian--ubuntu)
  - [macOS (Homebrew)](#macos-homebrew)
- [FreeRTOS Kütüphanesinin Eklenmesi (Adding FreeRTOS Kernel)](#freertos-kütüphanesinin-eklenmesi-adding-freertos-kernel)
  - [Yöntem 1: Doğrudan Git ile Klonlama (Önerilen)](#yöntem-1-doğrudan-git-ile-klonlama-önerilen)
  - [Yöntem 2: Git Submodule Olarak Ekleme](#yöntem-2-git-submodule-olarak-ekleme)
- [Project Structure](#project-structure)
- [Build & Run](#build--run)
  - [1. Building the Project](#1-building-the-project)
  - [2. Running under QEMU Simulation](#2-running-under-qemu-simulation)
  - [3. How to Exit QEMU](#3-how-to-exit-qemu)
  - [4. Cleaning Build Artifacts](#4-cleaning-build-artifacts)
- [Debugging with GDB](#debugging-with-gdb)
- [Hardware & Architecture Details](#hardware--architecture-details)

---

## Project Overview

- **Target Architecture**: ARM Cortex-M4 (`-mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16`)
- **Emulated Machine**: ARM MPS2 AN386 (`-M mps2-an386`)
- **Kernel**: FreeRTOS Kernel V10+ (ARM_CM4F Port, Heap_4)
- **UART**: CMSDK APB UART @ `0x40004000` mapped to standard I/O

---

## Requirements & Prerequisites

To build and run this project, you need:

1. **GNU Arm Embedded Toolchain** (`arm-none-eabi-gcc`, `arm-none-eabi-size`, `arm-none-eabi-objcopy`)
2. **QEMU for ARM** (`qemu-system-arm`)
3. **Make** build utility
4. **Git**

### Windows
You can install the tools using [Chocolatey](https://chocolatey.org/) or [Scoop](https://scoop.sh/):
```powershell
# Using Chocolatey
choco install gcc-arm-embedded make qemu git

# Using Scoop
scoop install arm-none-eabi-gcc make qemu git
```
*Ensure that the bin directories (e.g. `arm-none-eabi-gcc`, `qemu-system-arm`, and `make`) are added to your system `PATH`.*

### Linux (Debian / Ubuntu)
```bash
sudo apt update
sudo apt install gcc-arm-none-eabi binutils-arm-none-eabi gdb-multiarch qemu-system-arm make git
```

### macOS (Homebrew)
```bash
brew install --cask gcc-arm-embedded
brew install qemu make git
```

---

## FreeRTOS Kütüphanesinin Eklenmesi (Adding FreeRTOS Kernel)

Bu projede resmi [FreeRTOS-Kernel](https://github.com/FreeRTOS/FreeRTOS-Kernel) kütüphanesi kullanılmaktadır. `FreeRTOS/` dizini `.gitignore` dosyasında hariç tutulduğu için projeyi ilk kez indirdiğinizde kütüphaneyi aşağıdaki yöntemlerden biriyle eklemeniz gerekir:

### Yöntem 1: Doğrudan Git ile Klonlama (Önerilen)
Proje kök dizinindeyken resmi FreeRTOS Kernel deposunu `FreeRTOS` klasörü olarak klonlayın:

```bash
git clone https://github.com/FreeRTOS/FreeRTOS-Kernel.git FreeRTOS
```

*(Opsiyonel)* Sadece en son sürümü ve hafif geçmişi çekmek için:
```bash
git clone --depth 1 https://github.com/FreeRTOS/FreeRTOS-Kernel.git FreeRTOS
```

---

### Yöntem 2: Git Submodule Olarak Ekleme
Eğer FreeRTOS'u bir Git alt modülü (submodule) olarak takip etmek isterseniz:

```bash
# Alt modülü ekleme
git submodule add https://github.com/FreeRTOS/FreeRTOS-Kernel.git FreeRTOS

# Başka bir bilgisayarda repoyu klonlarken alt modülü çekmek için:
git clone --recurse-submodules <PROJE_REPO_URL>
# veya sonradan:
git submodule update --init --recursive
```

---

### Kütüphane Dizin Yapısı Kontrolü
İndirme tamamlandığında `FreeRTOS/` klasörünün altında Makefile'ın beklediği şu dosyaların bulunduğundan emin olun:
- `FreeRTOS/tasks.c`
- `FreeRTOS/list.c`
- `FreeRTOS/queue.c`
- `FreeRTOS/include/` (FreeRTOS başlık dosyaları)
- `FreeRTOS/portable/GCC/ARM_CM4F/port.c`
- `FreeRTOS/portable/MemMang/heap_4.c`

---

## Project Structure

```text
├── FreeRTOS/                  # Resmi FreeRTOS-Kernel kaynak kodları (Git clone / submodule)
│   ├── include/               # FreeRTOS çekirdek başlık dosyaları
│   ├── portable/
│   │   ├── GCC/ARM_CM4F/      # ARM Cortex-M4F portu
│   │   └── MemMang/heap_4.c   # Heap 4 dinamik bellek yöneticisi
│   ├── tasks.c                # Görev (Task) yönetimi
│   ├── queue.c                # Kuyruk / Semafor desteği
│   └── list.c                 # FreeRTOS liste veri yapısı
├── src/
│   ├── startup.c              # Vektör tablosu, Reset Handler, ISR eşlemeleri
│   └── main.c                 # UART sürücüsü ve FreeRTOS görevleri
├── FreeRTOSConfig.h           # FreeRTOS çekirdek konfigürasyonu
├── linker.ld                  # Flash & RAM bellek haritası linker betiği
├── Makefile                   # Derleme ve QEMU çalıştırma kuralları
├── .clangd                    # Clangd LSP konfigürasyonu
├── .gitignore                 # Git ignore kuralları (FreeRTOS/ dahil)
└── readme.md                  # Proje dokümantasyonu
```

---

## Build & Run

### 1. Building the Project
Compile the source code and generate the ELF binary:
```bash
make
# or
make all
```

This compiles all files into the `build/` directory and produces `build/freertos_qemu.elf`.

### 2. Running under QEMU Simulation
Launch the FreeRTOS ELF binary inside QEMU:
```bash
make run
```
*Under the hood, this executes:*
```bash
qemu-system-arm -M mps2-an386 -cpu cortex-m4 -nographic -serial mon:stdio -kernel build/freertos_qemu.elf
```

**Expected Output:**
```text
>>> QEMU Baslatildi, FreeRTOS Baslatiliyor... <<<
FreeRTOS QEMU uzerinde calisiyor!
FreeRTOS QEMU uzerinde calisiyor!
...
```

### 3. How to Exit QEMU
When running with `-serial mon:stdio` / `-nographic`:
- Press <kbd>Ctrl</kbd> + <kbd>A</kbd>, release, then press <kbd>X</kbd>.

### 4. Cleaning Build Artifacts
To remove compiled object files and the `build/` folder:
```bash
make clean
```

---

## Debugging with GDB

You can debug your FreeRTOS application step-by-step using QEMU's built-in GDB server:

1. **Start QEMU in waiting/freeze mode**:
   ```bash
   qemu-system-arm -M mps2-an386 -cpu cortex-m4 -nographic -serial mon:stdio -kernel build/freertos_qemu.elf -s -S
   ```
   - `-s`: Opens a GDB server on TCP port `1234`.
   - `-S`: Freezes the CPU at reset until GDB connects and issues a continue command.

2. **In a separate terminal, launch GDB**:
   ```bash
   arm-none-eabi-gdb build/freertos_qemu.elf
   ```

3. **Connect and debug inside GDB**:
   ```gdb
   (gdb) target remote localhost:1234
   (gdb) load
   (gdb) break main
   (gdb) continue
   ```

---

## Hardware & Architecture Details

| Parameter | Configuration |
| :--- | :--- |
| **MCU Core** | ARM Cortex-M4 (with FPU support) |
| **System Clock** | 25 MHz (`configCPU_CLOCK_HZ`) |
| **Tick Rate** | 1000 Hz / 1 ms (`configTICK_RATE_HZ`) |
| **Flash Memory** | 512 KB (`0x00000000` - `0x00080000`) |
| **SRAM Memory** | 128 KB (`0x20000000` - `0x20020000`) |
| **FreeRTOS Heap** | 32 KB (`configTOTAL_HEAP_SIZE`) |
| **UART0 Base** | `0x40004000` (CMSDK APB UART) |
