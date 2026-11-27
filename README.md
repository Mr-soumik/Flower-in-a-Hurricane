# Flower-in-a-Hurricane
Play lyric-style videos on a 0.96" SSD1306 OLED with an ESP32. Auto-zoom text, beat-synced effects, runs from flash with no SD card. By TechTadka360.
<div align="center">

# 🎬 ESP32 OLED Video Player

**Play a hype lyric animation on a 0.96" SSD1306 OLED with an ESP32, no SD card needed.**

![Platform](https://img.shields.io/badge/platform-ESP32-blue?logo=espressif&logoColor=white)
![Display](https://img.shields.io/badge/display-SSD1306%20128x64-black)
![IDE](https://img.shields.io/badge/Arduino%20IDE-compatible-00979D?logo=arduino&logoColor=white)
![Python](https://img.shields.io/badge/converter-Python%203-3776AB?logo=python&logoColor=white)
![License](https://img.shields.io/badge/license-MIT-green)

Built by **[TechTadka360](https://youtube.com/@techtadka360official?si=HCETatjpMbLT4g3x)** · [GitHub @Mr-soumik](https://github.com/Mr-soumik)

</div>

---

## ✨ Overview

This project turns a normal video into a smooth, looping 1-bit animation that runs directly on an ESP32 and a 128×64 OLED. The frames are stored in the ESP32's flash memory, so the whole thing needs only two parts and four wires.

The included converter is tuned for **lyric-style videos**. It finds the bold text, zooms in on it so the words stay big and easy to read, and draws black ink on a lit screen. It also adds some effects to make the result look good on social media.

## 🔥 Features

- **Plays from flash.** No SD card, no extra modules. 186 frames fit in about 190 KB.
- **Smart zoom.** The camera follows the lyrics so the words stay readable without squashing.
- **Black-on-lit look.** Bold black text on a bright screen, easy to film.
- **Hype effects.**
  - A spinning flower that blooms and pops on the beat.
  - Twinkling sparkles.
  - A border that thickens on each beat.
- **Beat detection from the video's audio.** The effects sync to the song automatically.
- **Reusable player.** One sketch plays any video. To change the video, replace only `video_data.h`.
- **Fast I2C.** Runs at 800 kHz for smooth 12 FPS playback.

## 🧰 Hardware

| Part | Quantity |
|---|---|
| ESP32 Dev Module | 1 |
| 0.96" SSD1306 OLED (I2C, 128×64, address `0x3C`) | 1 |
| Breadboard and jumper wires | 4 wires |

### Wiring

| OLED | ESP32 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

## 📁 Project Structure

```
esp32-oled-video-player/
├── oled_video/
│   ├── oled_video.ino        # Player sketch (same for every video)
│   └── video_data.h          # Frame data (this is the only file that changes)
├── lyric_to_oled.py          # Converter for lyric videos (auto-zoom + effects)
├── video_to_oled.py          # Simple converter (stretches the whole video)
└── README.md
```

## 🚀 Quick Start

### 1. Install the libraries

In the Arduino IDE, open **Library Manager** and install:

- `Adafruit SSD1306`
- `Adafruit GFX Library`

### 2. Set up the ESP32 board

Install the **esp32 by Espressif Systems** board package, then select **ESP32 Dev Module**.

### 3. Upload

1. Open `oled_video/oled_video.ino`.
2. Make sure `video_data.h` is in the same folder.
3. Select your board and port, then click **Upload**.

The video starts playing and loops forever.

## 🎞️ Use Your Own Video

You need Python 3, `ffmpeg`, `numpy` and `Pillow`.

```bash
pip install numpy pillow
```

**Lyric videos** (auto-zoom, black text, hype effects):

```bash
python3 lyric_to_oled.py my_video.mp4
```

**Any other video** (whole frame, stretched to fit):

```bash
python3 video_to_oled.py my_video.mp4
```

Both scripts write a new `oled_video/video_data.h`. Copy it over the old one and upload again. Do not change `oled_video.ino`.

### Settings

Open `lyric_to_oled.py` and edit the values at the top:

| Setting | What it does | Default |
|---|---|---|
| `fps` | Playback speed in frames per second | `12` |
| `MIN_W` | Smallest zoom window. Lower means closer zoom | `420` |
| `MARGIN` | Space around the text. Higher means more zoomed out | `1.3` |
| `SMOOTH` | Camera speed. Higher means faster movement | `0.35` |
| `EDGE_T` | How much background art is drawn | `9` |

## 📏 Memory Guide

Each frame is 1,024 bytes (128 × 64 pixels, 1 bit per pixel).

| Length at 12 FPS | Frames | Flash used |
|---|---|---|
| 15 s | 180 | ~180 KB |
| 60 s | 720 | ~720 KB |
| 100 s | 1,200 | ~1.2 MB |

The default ESP32 partition holds about 1.3 MB. For longer videos, choose a **Huge APP** partition scheme in the Arduino IDE.

## 🛠️ Troubleshooting

| Problem | Fix |
|---|---|
| Blank screen | Check the wiring. Try address `0x3D` in `oled_video.ino` if `0x3C` does not work. |
| Choppy or flickering video | Lower the I2C speed in `Wire.setClock()` to `400000`. |
| Text is hard to read | Raise `MIN_W` for a wider view, or lower it for a closer zoom. |
| Upload fails with a size error | Choose **Huge APP** under *Tools → Partition Scheme*. |
| No audio | The OLED cannot play sound. Play the music from your phone or a speaker. |

## 🤝 Contributing

Ideas and pull requests are welcome. Open an issue first if you want to suggest a bigger change.

## 📄 License

Released under the [MIT License](LICENSE).

## 📺 Follow TechTadka360

If this project helped you, please ⭐ the repo and follow for more ESP32 and Arduino builds on **YouTube, Instagram and Facebook**.
