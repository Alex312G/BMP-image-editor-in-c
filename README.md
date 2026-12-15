# BMP Image Editor in C

A command-line batch image processor written in C for manipulating 24-bit RGB `.bmp` images. The program reads sequential editing instructions from a script file (`comenzi.txt`), manages multiple named images in memory simultaneously, and exports the processed results as `.bmp` files.

## Features

- **Multi-Image Workspace:** Load and create up to **1,001** named images in a single session.
- **Scripted Batch Processing:** Execute pipelines of image transformations from `comenzi.txt`.
- **Geometric Transformations:** Crop rectangular regions or pad rectangular images into centered squares.
- **Drawing & Compositing:** Create blank canvases, fill images with solid RGB colors, draw colored rectangle outlines, and paste images onto one another.
- **Color & Convolution Filters:** Convert images to grayscale or apply 3×3 convolution kernels (Box Blur, Gaussian Blur, Sharpen, Laplacian Edge Detection, and Emboss).
- **Automatic Export & Cleanup:** Automatically saves every active image as `<image_name>.bmp` upon completion and frees all dynamically allocated memory.

## Project Structure

```text
BMP-image-editor-in-c/
├── main_textfile.c    # Core command parser, memory management, and image processing logic
├── bmp_io_rgb.h       # Custom BMP reader/writer header (bmp_read / bmp_write)
├── comenzi.txt        # Input script containing image editing commands
└── README.md
