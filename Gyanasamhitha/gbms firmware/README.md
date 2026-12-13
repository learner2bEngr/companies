
# GBMS Application

This repository contains our Battery Management System (BMS) application, designed to demonstrate best practices in structuring Zephyr-based applications. The repository serves as a practical reference and includes various features such as:

- Zephyr application development
- Workspace configuration
- Custom modules and drivers
- Continuous Integration setups

## Initialization

### Setting Up the Workspace

To get started, you'll need to set up your workspace and clone the necessary repositories:

1. **Create and Navigate to Workspace Directory:**
   ```shell
   mkdir gbms_wsp && cd gbms_wsp
   ```

2. **Clone the `gbms_firmware` Repository:**
   Replace `<username>` with your actual username.
   ```shell
   git clone ssh://<username>@source.gytechs.com:29418/gytechs/gbms_firmware_m0
   cd gbms_firmware_m0
   ```

      **For example:**
      ```shell
      git clone ssh://example@source.gytechs.com:29418/gytechs/gbms_firmware_m0
      cd gbms_firmware_m0
      ```

3. **Run the Initial Setup Script:**
   - For Windows:
     ```shell
     python initial_setup.py
     ```
   - For Linux:
     ```shell
     python ./initial_setup.py
     ```

4. **Update the Workspace Configuration:**
   After successful setup, update the `C_Cpp.default.compilerPath` and GDB path in the respective `.code-workspace` file for your operating system.

## Building and Running the Application

You can build and run the application using Visual Studio Code tasks or via the command line.

### Using Visual Studio Code

1. Open the respective OS-based `.code-workspace` file with Visual Studio Code.

2. Use the **Build Task** to compile the application.

3. Use the **Flash Task** to upload the firmware to the board.

### Using Command Line

Alternatively, you can build and flash the firmware using command-line tools:

1. **Navigate to the `gbms_firmware` Directory:**
   ```shell
   cd gbms_firmware_m0
   ```

2. **Build the Firmware:**
   Replace `g_bms` with your target board and `src` with your source code directory.
   ```shell
   west build -b g_bms src
   ```

3. **Flash the Firmware to the Board:**
   ```shell
   west flash
   ```
