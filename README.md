# Lab Assistant

A command-line tool for basic circuit calculations. This version implements Module 1. Main menu options 2–5 show a planned-feature message and return to the menu.

## Build and run

Open a terminal in the folder containing the `Makefile`. GCC and GNU Make must be available on your PATH.

**Windows PowerShell (MinGW-w64)**

```powershell
mingw32-make
.\lab-assistant.exe
```

**Linux**

```sh
make
./application.out
```

## Use the program

Select **1** from the main menu to open Module 1.

| Option | Action |
| --- | --- |
| 1 | Calculate voltage, current, resistance or power |
| 2 | Calculate the equivalent resistance of resistors in series or parallel |
| 3 | Calculate the RC time constant or capacitor voltage during charging or discharging |
| 4 | View the theoretical result you saved during this run |
| 0 | Return to the main menu |

For a quick check, choose **1 → 1 → 1** from the main menu to calculate voltage using `V = IR`. Enter `0.01` A, select **2** for kΩ, and enter `0.5`. The result is `Voltage = 5 V`. Select **1** at the save prompt to keep it for this run. To quit, return to the main menu and select **6**.

## Run the tests

Run `mingw32-make test` on Windows or `make test` on Linux. The test program prints the expected result, the actual result and PASS or FAIL for each case.
