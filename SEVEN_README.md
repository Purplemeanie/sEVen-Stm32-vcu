# All you need to know about the sEVen Zombie
2026-01-03

## New Classes

| Parent Class   | C File      | H File     |
| -------------- | ----------- | ---------- |
| Vehicle        | sEven.cpp   | sEVen.h    |
| Inverter       | CTi4.cpp    | CTi4.h     |
| Traction_DC2DC | BDC668.cpp  | BDC668.h   |
| BMS            | EMUS_G1.cpp | EMUS_G1.h. |

# Project Seven Weirdities

So the idea is to keep the changes I make to the orignal code as minimal as possible. The big additions come because I need to add new devices, cars, etc. 

- New Devices:
    - Vehicle : SEVEN
    - Inverter: CTI4
    - Shunt : BDC668
    - BMS : EMUS G1
- Existing Devices:
    - FOCCI
    - Elcon DCDC
    - Elcon OBC

So the changes to existing files are:
- param_orj.h : Add all the new device types, their names and indexes in here so they can be found in the web interface
- stm32_vcu.cpp : 
    - Add new include files for new devices
    - Add new static definitions for the new devices - yeuch!
    - Add TaskXXX calls for the new shunt-like device BDC668. I'm not madly keen on this approach, but it seemed better than creating a whole new device class for Traction-DCDC.
    - Changes to get SOC from BMS and not calculate it
    - Add switch clauses so selectedXXX can point to the new devices (shunts aren't supported like that grrr)
- Makefile : Add new files to be compiled and linked

## Cantools

### Install

Cantools is installed with (use PipX as that installs python to be used on the command line, pip shoulud be used in a venv):

```
pipx install cantools
```

### Cantools Command line options

```
cantools generate_c_source --use-float --prune BDC668_VCAN.dbc
```

The prune option didn't seem to do much good. I'm a but worried about getting cantools to generate the scaling with its float option. All sorts of things in the Brusa DBC file then become float that I don't think should be. Hopefully the standard type conversions will sort it all out 

# Flashing Zombie Main Board and EVBMW Supplied ESP8266 Wifi Board

## Flashing Main Zombie Board

### STM ST-LINK V2 (The white puck)

Wiring needs to be:

| ST-LINK | ST-LINK Func | Zom Board         | Comments                                                |
|---------|--------------|-------------------|---------------------------------------------------------| 
| 1       | VTRef        | 3v3               |                                                         | 
| 7       | SWDIO        | D                 |                                                         | 
| 9       | SWCLK        | C                 |                                                         |
| 15      | NRST         | Chip Side of C12  |                                                         |
| 19      | VDD          | 5V                | If not powering board externally<br>by 56 pin connector |

The VTRef signal is needed so the ST-LINK can detect the logic voltage level it needs (3v3 or 5v). Zom needs 3v3 connection here.

The 5V connection can be used when you're not powering the board from the 12V on the 56 pin main connector. So the board can be powered out of the car/test-bench via this 5V, just for programming (it won't power much more than the main processor and don't expect anything other than programming to work).

#### STCubeProgrammer

The ST-CubeProgrammer can be used on (at least) Windows and Mac to load the board. If you get errors when trying to connect then make sure you have the VTRref connected.

- Programming and Erasing -> 
    - Browse -> .hex, .bin, .elf (standard project doesn't create the .elf but the Stm32-vcu (no extension is a .elf))
    - Start Programming

### Cheapo Knock Off Programmers (USB Stick off Amazon)

| ST-LINK | ST-LINK Func | Zom Board         | Comments                                                |
|---------|--------------|-------------------|---------------------------------------------------------| 
| 1       | VTRef        | 3v3               |                                                         | 
| 7       | SWDIO        | D                 |                                                         | 
| 9       | SWCLK        | C                 |                                                         |
| 15      | NRST         | Chip Side of C12  |                                                         |
| 19      | VDD          | 5V                | If not powering board externally<br>by 56 pin connector |

### Web Interface

UPDATE -> Firmware -> Install firmware from file -> arduino-file.bin

### MS Visual Studio Code

This is a bit more complicated. But in essence it can be done (there are other ways) with:

Here's a launch.json:

```json
{
	"version": "0.2.0",
	"configurations": [
		{
			"name": "Launch (Build, Flash and Attach)",
			"type": "cortex-debug",
			"request": "launch",
			"servertype": "openocd",
			"cwd": "${workspaceFolder}",
			"executable": "${workspaceFolder}/stm32_vcu",
			"device": "STM32F107VC",
			"configFiles": [
				"interface/stlink.cfg",
				"target/stm32f1x.cfg"
			],
			"svdFile": "${workspaceFolder}/STM32F107xx.svd",
			"preLaunchTask": "Build stm32 VCU",
			"openOCDLaunchCommands": [
				"adapter speed 1000"
			]
		},
		{
			"name": "Attach - make sure elf matches target",
			"type": "cortex-debug",
			"request": "attach",
			"servertype": "openocd",
			"cwd": "${workspaceFolder}",
			"executable": "${workspaceFolder}/stm32_vcu",
			"device": "STM32F107VC",
			"configFiles": [
				"interface/stlink.cfg",
				"target/stm32f1x.cfg"
			],
			"svdFile": "${workspaceFolder}/STM32F107xx.svd",
			// "preLaunchTask": "Build stm32 VCU",
			"postStartSessionCommands": [
 				 "continue"
			],
			"openOCDLaunchCommands": [
				"adapter speed 1000"
			]
		}
	]
}
```

And a tasks.json

```json
{
    "version": "2.0.0",
    "tasks": [
        {
            "label": "Build stm32 VCU",
            "type": "shell",
            "command": "make",
            "options": {
                "cwd": "${workspaceRoot}",
                "env": {
                    "PATH": "/Applications/ArmGNUToolchain/15.2.rel1/arm-none-eabi/bin:$PATH"
                }
            },
            "group": "build",
            "presentation": {
                "echo": true,
                "reveal": "always",
                "focus": false,
                "panel": "shared"
            },
            "args": [
                "all"
            ],
            // Use the standard less compilation problem matcher.
            "problemMatcher": "$gcc",
        },
        {
            "label": "Rebuild stm32 VCU",
            "type": "shell",
            "command": "make",
            "options": {
                "cwd": "${workspaceRoot}",
                "env": {
                    "PATH": "/Applications/ArmGNUToolchain/15.2.rel1/arm-none-eabi/bin:$PATH"
                }
            },
            "group": {
                "kind": "build",
                "isDefault": true
            },
            "presentation": {
                "echo": true,
                "reveal": "always",
                "focus": false,
                "panel": "shared"
            },
            "args": [
                "clean",
                "all"
            ],
            // Use the standard less compilation problem matcher.
            "problemMatcher": "$gcc",
        },
        {
            "label": "Clean stm32 VCU",
            "type": "shell",
            "command": "make",
            "options": {
                "cwd": "${workspaceRoot}",
                "env": {
                    "PATH": "/Applications/ArmGNUToolchain/15.2.rel1/arm-none-eabi/bin:$PATH"
                }
            },
            "group": "build",
            "presentation": {
                "echo": true,
                "reveal": "always",
                "focus": false,
                "panel": "shared"
            },
            "args": [
                "clean"
            ],
            // Use the standard less compilation problem matcher.
            "problemMatcher": "$gcc",
        }
    ]
}
```

- Coretex-Debug plugin
- open-ocd, sometimes openocd (Mac: brew install open-ocd)

## ESP8266

My logging can be got at from:

```
nc -ul 5514
```

Se the .md files in the web-interface github repo. But here's what I did...

The Wifi Board supplied by EVBMW is an ESP8266 based board. It's a ESP8266-12F NodeMCU Wemos LOLIN D1 compatible board.

### Create Bin

- Load sketch into Arduino IDE
- Settings -> Add ESP8266 boards json link in Settings (google it)
- Install the boards you just added the link for
- Boards Manager -> Set board to LOLIN(WEMOS) D1 R2 & mini
- Sketch -> Export Binary
- find the binary, probably in the build directory

Note: Arduino V2 doesn't support the .jar ESP upload tool that some web and AI searches will talk about. Command line upload works.

From the command line:

```
arduino-cli core update-index
arduino-cli compile -v --fqbn esp8266:esp8266:d1_mini sEVen-esp8266-web-interface.ino --build-path ./build
```

### Creating the SPIFFS filesystem image

#### Clean macOS junk

```
dot_clean -m data
```

#### Use Arduino ESP8266 mkspiffs

```
MK=~/Library/Arduino15/packages/esp8266/tools/mkspiffs/*/mkspiffs
"$MK" -b 8192 -p 256 -s 2076672 -c data spiffs.bin
```

#### Flash to 4M2M SPIFFS partition

```
esptool.py --baud 115200 write_flash 0x200000 spiffs.bin
```
# Reflashing ESP8266 Via Web Interface

### Bin built by Arduino 

- UPDATE -> Web Interface -> arduino.bin

### Web source files

Individual web source files can be uploaded with:

- FILES -> Upload file

## Reflashing ESP8266 from USB Port

If the ESP8266 is still connected to the Zombie board and the USB is connected, then we need to float the STM32 UART3 Rx and Tx pins. We can do that in the the debug console of VSC:

- Assumes we have initiated a debug session in VSC
- Pause the STM32
- Debugger Console:

```
 set $crh = *(unsigned int*)0x40010C04
 set *(unsigned int*)0x40010C04 = ($crh & ~(0xFu << 8) & ~(0xFu << 12))
```

The once the esptool command has done its stuff from below:

```
set $crh = *(unsigned int*)0x40010C04
set *(unsigned int*)0x40010C04 = ($crh & ~(0xFu<<8) & ~(0xFu<<12)) | (0xBu<<8) | (0x4u<<12)
```

I have tools/float_uart3.gdb and restore_uart3.gdb in tools. So from the debug console:

```
source tools/float_uart3.gdb or source tools/restore_uart3.gdb
```

MacOS:

```
esptool.py --port /dev/cu.usbserial-XX --baud 500000 write_flash 0x000000 sEVen-esp8266-web-interface.ino.bin
```

Then the SPIFFS can be uploaded with:

MacOS:
```
esptool.py --port /dev/cu.usbserial-XX --baud 500000 write_flash 0x100000 spiffs.bin
```

## Sending a web file from the command line

```
curl -F 'data=@/data/ui.js' http://10.0.1.20/edit
```

And the whole lot (tend to use this now)
```
for file in `ls -A1`; do curl -F "file=@$PWD/$file" esp8266fs.local/edit; done
```

# Setting FastUart
s
This is the magic string...

```
10.0.1.20/cmd?cmd=fastuart 0
```

But at the moment (2026-01-27) setting anything other than 0 stops everything. Need to figure out how to enable this in webUI

# Adding a new VALUE_ENTRY in param_prj.h

Seems I need to do a power cycle after adding the entry!

Also needed a power cycle after actually writing to the entry (idc2 in the BDC668 code in this case).