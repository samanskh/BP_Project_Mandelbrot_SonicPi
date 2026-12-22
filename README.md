# Burning Ship Fractal Animation

A C coursework project that renders the Burning Ship fractal as a sequence of BMP frames. A text configuration controls the camera moves and pauses. Separate Sonic Pi scripts provide piano and percussion for the soundtrack.

![Burning Ship fractal frame generated from the demo configuration](finalproject_done/preview.png)

[Watch the original project video](finalproject_done/final.mp4)

## Render the demo

From the repository root, build with GCC in PowerShell and render into an empty output directory:

```powershell
New-Item -ItemType Directory -Force -Path build/demo
gcc -std=c11 -O2 -Wall -Wextra finalproject_done/main.c -o build/fractal.exe -lm
Push-Location build/demo
..\fractal.exe ../../finalproject_done/demo.cfg
Pop-Location
```

The demo writes 72 frames at 640 × 360, starting at `00000.bmp`. Use a fresh output directory to render again. The program stops if a numbered frame already exists.

To encode the frames as MP4, run FFmpeg from the repository root:

```powershell
ffmpeg -framerate 24 -start_number 0 -i "build/demo/%05d.bmp" -c:v libx264 -pix_fmt yuv420p build/fractal.mp4
```

## Configuration

The first two non-empty lines give the image size (`width*height`) and the starting viewport (`minX,maxX,minY,maxY`). The renderer writes the initial frame and then writes one frame per step in each command.

| Command | Effect |
| --- | --- |
| `center -1.74,0.045:10` | Move to the given viewport center in 10 steps. |
| `zoom 9:30` | Magnify the current viewport by a factor of 9 over 30 steps. |
| `rotate 4:18` | Rotate the sampling coordinates by 4 degrees over 18 steps. |
| `hold 13` | Repeat the current frame 13 times. |

## Soundtrack

Open one of [the Sonic Pi scripts](finalproject_done) in Sonic Pi and press **Run**. Use **Record** to save a WAV. The demo render produces frames only. To combine it with the included recording, run:

```powershell
ffmpeg -i build/fractal.mp4 -i finalproject_done/music.wav -map 0:v:0 -map 1:a:0 -c:v copy -c:a aac -shortest build/fractal-with-audio.mp4
```

`beat1.rb` builds up the arrangement in layers. `beat2.rb` starts the piano and percussion loops together. `beat3.rb` adds a built-in sample and accepts an optional local WAV path. [Sonic Pi tutorial](https://sonic-pi.net/tutorial.html)

## Source layout

- [Final version](finalproject_done) contains the C renderer, demo configuration, Sonic Pi scripts, and the original audiovisual export.
- [Phase 1](FinalProject_BurningShip_phase1) preserves the earlier coursework version and its example configurations and renders.
