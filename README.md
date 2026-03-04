# MFC Calculator

A simple calculator application built with Microsoft Foundation Classes (MFC).

## Features

- Basic arithmetic operations: addition, subtraction, multiplication, division
- Decimal point support
- Clear and backspace functions
- Division by zero protection
- Clean, intuitive UI

## Requirements

- Microsoft Visual Studio 2019 or later
- Visual C++ with MFC support
- Windows operating system

## Building

1. Open the solution file `Calculator.sln` in Visual Studio (or create a new MFC Dialog-based project and add these source files)
2. Select your target platform (Win32/x64)
3. Build the solution (Ctrl+Shift+B)

If you don't have a solution file, you can create one:
1. Open Visual Studio
2. Create a new "MFC Application" project
3. Choose "Dialog based" application type
4. Replace the generated files with the ones in this repository
5. Add existing items: CalculatorDlg.h, CalculatorDlg.cpp, Calculator.h, Calculator.cpp, resource.h, Calculator.rc
6. Build

## Usage

Run the compiled `Calculator.exe`. The calculator supports:

- Click number buttons (0-9) to enter digits
- Click operation buttons (+, -, *, /) to select operation
- Click "=" to calculate result
- Click "C" to clear all
- Click "BS" to backspace (remove last digit)
- Click "." to add decimal point

## Project Structure

- `Calculator.h/.cpp` - Main application class
- `CalculatorDlg.h/.cpp` - Main dialog and calculator logic
- `MainFrm.h/.cpp` - Main frame window (not used in dialog-based version, kept for reference)
- `Calculator.rc` - Resource script with dialog template and icons
- `resource.h` - Resource ID definitions
- `stdafx.h/.cpp` - Precompiled header files

## License

MIT License - Feel free to use and modify as needed.
