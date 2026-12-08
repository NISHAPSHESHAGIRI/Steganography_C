# LSB Image Steganography in C
![LSB Steganography Poster](poster.png)
A C-based application that hides and extracts secret text messages within 24-bit BMP images using Least Significant Bit (LSB) steganography.

## Features
- Encodes secret text payload into BMP image pixels.
- Decodes hidden messages from stego-images.
- Command-line argument handling and validation.

## How to Run
```bash
make
./a.out -e secret.txt beautiful.bmp stego.bmp
