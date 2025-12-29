/*
 * Grayscale Image Converter - Hybrid C++ / Assembly Implementation
 *
 * This project demonstrates the hybrid approach to software development:
 * - C++ (High-Level): File I/O, memory management, user interface
 * - Assembly (Low-Level): Performance-critical pixel processing
 *
 * The grayscale conversion is implemented in Assembly (gray.asm) because:
 * 1. It processes millions of pixels in a tight loop
 * 2. Each pixel requires the same mathematical operation
 * 3. Register-level optimization can significantly reduce execution time
 *
 * Formula used: Gray = 0.299*R + 0.587*G + 0.114*B (ITU-R BT.601 standard)
 * Integer approximation: Gray = (299*R + 587*G + 114*B) / 1000
 */

#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <windows.h> // For high-resolution performance timing

using namespace std;

// ============================================================================
// ASSEMBLY FUNCTION DECLARATION
// ============================================================================
// The "extern C" block prevents C++ name mangling, allowing the linker
// to find the Assembly function by its exact name.
extern "C" {
// AssemblyGrayscale: Converts RGB pixel data to grayscale
// Parameters:
//   pixelData  - Pointer to the raw pixel array (BGR format, 3 bytes per pixel)
//   pixelCount - Total number of pixels to process
void AssemblyGrayscale(unsigned char *pixelData, int pixelCount);
}

// ============================================================================
// BMP FILE HANDLING (C++ - High-Level I/O)
// ============================================================================

/*
 * ReadBMP: Reads a 24-bit BMP file into memory
 *
 * This function handles:
 * - File opening and error checking
 * - BMP header parsing and validation
 * - Memory allocation for pixel data
 *
 * These tasks are ideal for C++ because:
 * - They involve complex I/O operations
 * - Error handling is straightforward with exceptions/return codes
 * - Memory management is simplified with std::vector
 */
vector<unsigned char> ReadBMP(const char *filename, int &width, int &height,
                              vector<unsigned char> &header) {
  ifstream file(filename, ios::binary);
  if (!file) {
    cerr << "Error: Could not open file " << filename << endl;
    return {};
  }

  // BMP Header is 54 bytes (14 byte file header + 40 byte DIB header)
  header.resize(54);
  file.read(reinterpret_cast<char *>(header.data()), 54);

  // Validate BMP signature
  if (header[0] != 'B' || header[1] != 'M') {
    cerr << "Error: Not a valid BMP file." << endl;
    return {};
  }

  // Extract image dimensions from header
  width = *(int *)&header[18];
  height = *(int *)&header[22];
  int bitDepth = *(short *)&header[28];

  if (bitDepth != 24) {
    cerr << "Error: Only 24-bit BMPs are supported." << endl;
    return {};
  }

  // Read pixel data
  int dataSize = width * height * 3;
  vector<unsigned char> data(dataSize);
  file.read(reinterpret_cast<char *>(data.data()), dataSize);

  return data;
}

/*
 * WriteBMP: Writes pixel data to a BMP file
 */
void WriteBMP(const char *filename, int width, int height,
              const vector<unsigned char> &header,
              const vector<unsigned char> &data) {
  ofstream file(filename, ios::binary);
  if (!file) {
    cerr << "Error: Could not create output file " << filename << endl;
    return;
  }

  file.write(reinterpret_cast<const char *>(header.data()), 54);
  file.write(reinterpret_cast<const char *>(data.data()), data.size());
}

// ============================================================================
// FIND FIRST BMP FILE IN TEST FOLDER
// ============================================================================
string FindFirstBMP(const string &folder) {
  WIN32_FIND_DATAA findData;
  string searchPath = folder + "\\*.bmp";
  HANDLE hFind = FindFirstFileA(searchPath.c_str(), &findData);

  if (hFind != INVALID_HANDLE_VALUE) {
    string result = folder + "\\" + findData.cFileName;
    FindClose(hFind);
    return result;
  }
  return "";
}

// ============================================================================
// MAIN PROGRAM FLOW
// ============================================================================
int main() {
  cout << "========================================" << endl;
  cout << " Grayscale Converter (C++ + Assembly)  " << endl;
  cout << "========================================" << endl << endl;

  // --- Step 1: Find and Load Image ---
  int width, height;
  vector<unsigned char> header;

  cout << "[C++] Searching for BMP in 'test' folder..." << endl;
  string inputFile = FindFirstBMP("test");

  if (inputFile.empty()) {
    cout << "Error: No BMP file found in 'test' folder!" << endl;
    return 1;
  }

  cout << "[C++] Found: " << inputFile << endl;
  cout << "[C++] Loading input image..." << endl;
  vector<unsigned char> pixels =
      ReadBMP(inputFile.c_str(), width, height, header);

  if (pixels.empty()) {
    cout << "Please place a 24-bit BMP file in the 'test' folder." << endl;
    return 1;
  }

  int pixelCount = width * height;
  cout << "[C++] Image loaded successfully!" << endl;
  cout << "      Dimensions: " << width << " x " << height << endl;
  cout << "      Total pixels: " << pixelCount << endl << endl;

  // --- Step 2: Process Image (Assembly handles pixel conversion) ---
  cout << "[ASM] Starting grayscale conversion..." << endl;

  // Measure execution time
  LARGE_INTEGER frequency, start, end;
  QueryPerformanceFrequency(&frequency);
  QueryPerformanceCounter(&start);

  // Call the Assembly function for performance-critical processing
  AssemblyGrayscale(pixels.data(), pixelCount);

  QueryPerformanceCounter(&end);
  double asm_time =
      (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;

  cout << "[ASM] Conversion complete!" << endl;
  cout << "      Processing time: " << asm_time * 1000 << " ms" << endl;
  cout << "      Throughput: " << (pixelCount / asm_time / 1000000)
       << " Mpixels/sec" << endl
       << endl;

  // --- Step 3: Save Output (C++ handles file I/O) ---
  cout << "[C++] Saving output image..." << endl;
  WriteBMP("output_grayscale.bmp", width, height, header, pixels);

  cout << "[C++] Output saved to 'output_grayscale.bmp'" << endl << endl;
  cout << "========================================" << endl;
  cout << " Processing Complete!                  " << endl;
  cout << "========================================" << endl;

  return 0;
}
