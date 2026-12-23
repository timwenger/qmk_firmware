# Red Cedar split Keyboard QMK Firmware

Follow [this link](https://github.com/timwenger/RedCedarDocs/tree/main/readme.md) for the associated build guide for this keyboard.

The idea to integrate game controller components comes from the [Dactyl TypeSafe](https://github.com/tewtham/dactyl-typesafe). The PS2 buttons are used for Control and Alt on each side, while the Nintendo Switch joysticks run the mouse and vertical + horizontal scroll. Have a look at the build guide below for how I integrated these components 👍. 


<img src="https://raw.githubusercontent.com/timwenger/RedCedarDocs/refs/heads/main/pics/RedCedarTopView.jpg" alt="Red Cedar keyboard, top view" width="700">

<img src="https://raw.githubusercontent.com/timwenger/RedCedarDocs/refs/heads/main/pics/RedCedarStackedView.jpg" alt="Red Cedar keyboard, stacked view" width="700">

## Keyboard Maintainer
[Tim Wenger](https://github.com/timwenger)

## Hardware
For full details, see [the associated build guide repo](https://github.com/timwenger/RedCedarDocs/tree/main/readme.md).

In summary though, this is a 3D printed, handwired case with a RP2040 pro micro footprint. Specifically, it uses this pinout:

<img src="https://raw.githubusercontent.com/timwenger/RedCedarDocs/refs/heads/main/pics/PinOut.png" alt="RP2040 pro micro pinout diagram" width="700">


## Compiling and flashing onto the keyboard processor
See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools) and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide) for more information. Brand new to QMK? Start with our [Complete Newbs Guide](https://docs.qmk.fm/#/newbs).

### First install WSL
```powershell
wsl --install
```

### Then clone this repo
clone it to the ~ home directory for simplicity

```bash
git clone https://github.com/timwenger/qmk_firmware.git
```

### Then install qmk
```bash
sudo apt update
sudo apt install -y git python3-pip pipx
pipx install qmk
pipx ensurepath
```

### Then install support for building your kb from within this repository
```bash
sudo apt install -y build-essential gcc-arm-none-eabi binutils-arm-none-eabi libnewlib-arm-none-eabi
git submodule update --init --recursive
```
### Then compile using this command
```bash
qmk compile -kb redcedar -km default

# or set defaults to make the command shorter
qmk config user.keyboard=redcedar user.keymap=default
qmk compile

```

Then simply drag and drop the following file onto the explorer window of the device once it's in bootloader mode and appears as a mass storage device
```
path\to\repo\qmk_firmware\redcedar_default.uf2
```

## Autocorrect

Corrects whole-word typos from
[autocorrect_dictionary.txt](./keymaps/default/autocorrect_dictionary.txt).
Corrections happen when a word ends with a space or punctuation, not inside
longer words.

Disabling autocorrect might be necessary at some point:
On the base layer, press the **B + D + G** combo (left hand, most right row) to toggle autocorrect.
QMK defaults autocorrect to on; toggle choice is saved across reboots and flashing.

After editing the dictionary, regenerate its data before compiling:

```bash
qmk generate-autocorrect-data keyboards/redcedar/keymaps/default/autocorrect_dictionary.txt -kb redcedar -km default
qmk compile -kb redcedar -km default
```

## How to get into bootloader mode

While debugging and you have access to the processors (2 ways):
1. while plugged into your computer via USB, hold down the boot button, then press the reset button 
2. hold down the boot button while plugging it into your computer via USB

Once it's all assembled and the QMK firmware is already running on the processors:
1. use the combos to enter boot loader mode. Check the `keyboards/redcedar/keymaps/default/combos.def` file for which keys to press simultaneously to activate bootloader mode.

## Debugging

### Monitoring your keystrokes to tune your keymap and timings:

1. Use the TOGGLE_DEBUG combo (Q + A + Z together) to toggle debug logging on/off.
    - Note that this is effectively a keystroke logger, so remember to toggle it off again when you're entering sensitive info.
2. On Windows, download and extract [hid_listen](https://www.pjrc.com/teensy/hid_listen.html).
   Put `hid_listen.exe` beside [qmk-console-decoder.ps1](./qmk-console-decoder.ps1) and open PowerShell in that folder.
3. Start the listener and pipe its output through the decoder:

   ```powershell
   .\hid_listen.exe | .\qmk-console-decoder.ps1
   ```

The decoder output shows firmware uptime (`Uptime=h:mm:ss.sss`), keys, and modifiers, with releases in gray.
It decodes six-key USB reports for a US layout with Caps Lock off. (red cedar has no caps key anyway)

`debug.action` is enabled in `keyboard.json`, generating `ACTION_DEBUG`. These include tap/hold, Chordal Hold, Flow Tap, and buffering messages. Other timestamped console messages also appear as `trace`. Trace timestamps indicate when messages were logged, not original physical event times.
Tracing is verbose and can affect timing, so use for short diagnostic captures.

Tap the debug combo again to disable logging. 

### General Debugging
For more options, see [QMK debugging](https://docs.qmk.fm/faq_debug).

## Pulling Upstream QMK into your fork
```bash
git remote add upstream https://github.com/qmk/qmk_firmware.git

# Align submodules with this branch first
git submodule update --init --recursive

git fetch upstream
git merge upstream/master

# Align submodules with the merged version
git submodule update --init --recursive

qmk compile

git push
```