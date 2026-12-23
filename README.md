# LG Remote

A native, four-page infrared remote for the LG 32LF510B-ZB. The FAP includes all 29 commands from LG_32LF510B.ir and all artwork. It uses the Flipper Zero's internal IR transmitter.

## Install

Copy `dist/lg_tv_remote.fap` to `SD Card/apps/Infrared/lg_tv_remote.fap` with qFlipper or an SD card reader. Open **Apps > Infrared > LG Remote**. The included build targets official firmware 1.5.1, hardware target 7, API 88.2.

## Use

Hold the Flipper with the screen above the directional pad. Directions below refer to the portrait screen. Tap the physical Back button to cycle pages. Hold Back to exit from any page. The four dots show the current page.

| Page | Directional pad | OK | Hold OK |
| --- | --- | --- | --- |
| Quick | Up/down change channel. Left/right decrease/increase volume. Hold to repeat. | Mute | Power |
| Navigation | Move the TV cursor. Hold to repeat. | Confirm | TV Back |
| Keypad | Move through the 3-column grid, wrapping at each edge. | Send the selected digit, Guide (book), or Info. | Sends once on press |
| Tools | Move through the 2-column grid. The caption identifies the selected icon. | Send selected command | Sends once on press |

Tools contains Input, Settings, Quick Menu, Guide, Info, Exit, TV/Radio, TV Back, Power and Mute. For Input from launch, tap Back three times, then OK. The keypad and tools selections persist independently until the app exits. Every launch starts on Quick.

Buttons invert to show focus or activity. The small bars in the header pulse when a send is requested. The display reports local button activity only.

## Build on Windows

With uFBT installed on PATH and its official SDK configured, run `build.bat` from the extracted project. uFBT writes the installable FAP to `dist\lg_tv_remote.fap`. The checked-in generated headers are sufficient for a normal build.

## Source and artwork

- `main.c` connects the portrait viewport, input queue and timed feedback.
- `input.c` handles gestures, selection and command routing. Portrait direction mapping is provided by the SDK viewport.
- `tx.c` serializes IR operations on a separate thread. A held key starts the SDK infrared worker with the NEC encoder. The worker starts a fresh signal and continues the same encoder for repeat frames until release or page change. Single actions use one decoded transmission.
- `ui.c` draws the compiled one-bit faces, selection, contextual labels and activity feedback.
- `generated/commands.h` contains the decoded protocol, address and command values. To regenerate after editing the IR file, run `python tools/commands.py`.
- `tools/art.py` contains the custom glyphs, icons and layouts. Running it with Python and Pillow regenerates the 10 by 10 launcher icon, compiled artwork, native previews and nearest-neighbor enlargements. Python and Pillow are desktop authoring tools.
- `previews/` includes the 64 by 128 and 384 by 768 versions of every screen.

## Verification

The supplied FAP passed uFBT APPCHK. Desktop checks exercised all 29 commands through the C input handler, including grid wraparound, independent selection memory, release handling, overlapping gestures and mutually exclusive short/long actions. The four initial screen images were reviewed at enlarged scale. Physical transmission, range and TV response require a hardware test.
