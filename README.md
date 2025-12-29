# Assembly Grayscale Converter

A hybrid C++ / x64 Assembly project that demonstrates the integration of high-level and low-level programming for image processing.

## Project Overview

This project converts color BMP images to grayscale using a hybrid approach:

- **C++ (High-Level)**: Handles file I/O, memory management, and user interface
- **Assembly (Low-Level)**: Handles the performance-critical pixel processing loop

### Why Assembly?

The grayscale conversion processes millions of pixels in a tight loop. Each pixel requires the same mathematical operation, making it an ideal candidate for register-level optimization in Assembly.

## Grayscale Formula

Uses the ITU-R BT.601 standard luminosity formula:

```
Gray = 0.299 × R + 0.587 × G + 0.114 × B
```

Integer approximation used in Assembly:
```
Gray = (299 × R + 587 × G + 114 × B) / 1000
```

## Files

| File | Language | Purpose |
|------|----------|---------|
| `grayscale.cpp` | C++ | File I/O, memory management, timing |
| `gray.asm` | x64 MASM | Pixel processing (performance-critical) |

## Build Requirements

- Visual Studio 2019 or later
- MASM build customization enabled

### Build Steps

1. Open `grayscale.sln` in Visual Studio
2. Right-click project → Build Dependencies → Build Customizations → Check `masm`
3. Build and run (F5)

## Usage

1. Place a 24-bit BMP image named `test.bmp` in the `test/` folder
2. Run the program
3. Output is saved as `output_grayscale.bmp`

## Sample Output

```
========================================
 Grayscale Converter (C++ + Assembly)  
========================================

[C++] Loading input image...
[C++] Image loaded successfully!
      Dimensions: 4000 x 3000
      Total pixels: 12000000

[ASM] Starting grayscale conversion...
[ASM] Conversion complete!
      Processing time: 53.19 ms
      Throughput: 225.64 Mpixels/sec

[C++] Saving output image...
[C++] Output saved to 'output_grayscale.bmp'

========================================
 Processing Complete!                  
========================================
```

## License

MIT License
