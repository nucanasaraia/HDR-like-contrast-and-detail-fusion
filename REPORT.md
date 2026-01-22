# FSIV HDR Fusion Project – Report

## Overview
This project implements an HDR-like image enhancement pipeline that combines **contrast** and **detail** enhancement, followed by gamma correction. 
The software supports both **interactive mode** with trackbars and **non-interactive** batch processing.
---
## Building the Software

1. Open a terminal in the project folder.
2. Create and navigate to a build folder:

```bash
mkdir build
cd build
cmake ..
make
The executable will be named hdr_fusion.

Running the Software
./hdr_fusion [-i] [-l] [--clahe] [-d] 
             [--alpha=<float=0.6>] [--gain=<float=1.2>] [--sigma=<float=5.0>]
             [--gamma=<float=1.0>] [--clip=<float=3.0>] [--tiles=<int=8>]
             <input_img> <output_img>

Flag	Description:
-i	Interactive mode with trackbars
-l	Process luma only (HSV V channel) for color images; grayscale images always processed entirely
--clahe	Use CLAHE for contrast branch (otherwise, global histogram equalization)
-d	Show debug branch windows (contrast and detail branches), only in interactive mode

Named Parameters
Parameter	Default	Description
--alpha	0.6	Fusion weight toward contrast branch [0.0–1.0]
--gain	1.2	Unsharp gain (detail strength) [0.0–10.0]
--sigma	5.0	Gaussian blur sigma for unsharp mask [0.1–20.0]
--gamma	1.0	Output gamma correction [0.1–3.0]
--clip	3.0	CLAHE clip limit [0.1–10.0]
--tiles	8	CLAHE grid size per dimension [2–32]

Examples
1. Interactive mode with debug windows
bash
./hdr_fusion -i -l --clahe -d radiografia.png output.png
Adjust alpha, gain, sigma, gamma, clip, and tiles interactively using trackbars.

2. CLAHE contrast enhancement examples
Parameters: -l --clahe alpha=1.0 gain=0.0 gamma=1.0 tiles=8

Clip value	Command
./hdr_fusion -l --clahe --alpha=1.0 --gain=0.0 --gamma=1.0 --clip=2 --tiles=8 radiografia.png out_clip2.png
./hdr_fusion -l --clahe --alpha=1.0 --gain=0.0 --gamma=1.0 --clip=4 --tiles=8 radiografia.png out_clip4.png
./hdr_fusion -l --clahe --alpha=1.0 --gain=0.0 --gamma=1.0 --clip=8 --tiles=8 radiografia.png out_clip8.png

3. Detail enhancement examples
Parameters: -l alpha=0.0 gamma=1.0

Gain / Sigma	Command
gain=0.6, sigma=2	./hdr_fusion -l --alpha=0.0 --gamma=1.0 --gain=0.6 --sigma=2 radiografia.png out_detail1.png
gain=1.2, sigma=5	./hdr_fusion -l --alpha=0.0 --gamma=1.0 --gain=1.2 --sigma=5 radiografia.png out_detail2.png
gain=1.5, sigma=9	./hdr_fusion -l --alpha=0.0 --gamma=1.0 --gain=1.5 --sigma=9 radiografia.png out_detail3.png

4. Fusion weight (alpha) examples
Parameters: -l --clahe clip=3.0 tiles=8 gain=1.0 sigma=5 gamma=1.0

Alpha	Command
0.0	./hdr_fusion -l --clahe --clip=3 --tiles=8 --gain=1.0 --sigma=5 --gamma=1.0 --alpha=0.0 radiografia.png out_alpha0.png
0.4	./hdr_fusion -l --clahe --clip=3 --tiles=8 --gain=1.0 --sigma=5 --gamma=1.0 --alpha=0.4 radiografia.png out_alpha04.png
0.7	./hdr_fusion -l --clahe --clip=3 --tiles=8 --gain=1.0 --sigma=5 --gamma=1.0 --alpha=0.7 radiografia.png out_alpha07.png
1.0	./hdr_fusion -l --clahe --clip=3 --tiles=8 --gain=1.0 --sigma=5 --gamma=1.0 --alpha=1.0 radiografia.png out_alpha1.png

Trackbars allow real-time adjustment of alpha, gain, sigma, gamma, clip, and tiles.
Press s to save the current interactive output.

Grayscale global equalization:
-l off, no --clahe, alpha=1.0, gain=0.0, gamma=1.0
Color HSV processing:
-l on, --clahe, clip=3.0, tiles=8, alpha=0.6, gain=1.0, sigma=5, gamma=0.9
Low-contrast hazy scene:
-l on, --clahe, sweep clip and tiles with alpha=1.0, gain=0.0

Compulsory images:
radiografia.png, kodim16.png
Optional images:
kodim24.png
