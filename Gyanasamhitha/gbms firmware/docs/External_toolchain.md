
# Zephyr Development External Tool Chain Setup

This guide details the steps to set up a development environment for Zephyr projects using the GNU Arm Embedded toolchain. It covers the installation of necessary tools and the configuration of environment variables, providing a foundation for building Zephyr-based applications.

## Prerequisites

Before starting, ensure you have:

- A compatible operating system (Windows, macOS, or Linux).
- Basic familiarity with terminal commands.

## Installation Steps

### Method 1: Add in Terminal

#### 1. Install the GNU Arm Embedded Toolchain

Download and install the GNU Arm Embedded toolchain for your operating system:

- **Linux/macOS**: Download from the [official GNU Arm Embedded page](https://developer.arm.com/tools-and-software/open-source-software/developer-tools/gnu-toolchain/gnu-rm/downloads) and extract it to a suitable directory, e.g., `/home/username/gnu_arm_embedded`.
- **Windows**: Download from the same page and install, typically in `C:\gnu_arm_embedded` or another directory of your choice.
- **STM32**: Download from the STM website page and install, typically in the respective installed directory or another directory of your choice.

   **Note**: On macOS Catalina or later, you might need to modify a security policy to allow the toolchain to run from the terminal.

#### 2. Set Environment Variables

Configure the environment variables to point to the GNU Arm Embedded toolchain:

- **Linux/macOS**:
   Open your terminal and execute the following commands:
   ```shell
   export ZEPHYR_TOOLCHAIN_VARIANT=gnuarmemb
   export GNUARMEMB_TOOLCHAIN_PATH=/path/to/gnu_arm_embedded
   ```
   Replace `/path/to/gnu_arm_embedded` with the actual path where you extracted the toolchain.

- **Windows**:
   Open Command Prompt and set the variables:
   ```cmd
   set ZEPHYR_TOOLCHAIN_VARIANT=gnuarmemb
   set GNUARMEMB_TOOLCHAIN_PATH=C:\path\to\gnu_arm_embedded
   ```
   Adjust the path according to your installation directory.

#### 3. Verify the Setup

Ensure the environment variables are set correctly:

- **Linux/macOS**:
   ```shell
   echo $ZEPHYR_TOOLCHAIN_VARIANT
   echo $GNUARMEMB_TOOLCHAIN_PATH
   ```

- **Windows**:
   ```cmd
   echo %ZEPHYR_TOOLCHAIN_VARIANT%
   echo %GNUARMEMB_TOOLCHAIN_PATH%
   ```

   The output should reflect the values you set.
   Open the respective `xxx.code-workspace` file from that termianl or shell, compile, flash, and debug as usual.

### Method 2: Add Variables in main CMakeLists.txt

#### 1. Set the Environment Variables in CMakeLists.txt

- Add the following lines to your main `CMakeLists.txt` file:
  ```cmake
  set(ZEPHYR_TOOLCHAIN_VARIANT gnuarmemb)
  set(GNUARMEMB_TOOLCHAIN_PATH /path/to/tool/chain/)
  ```
  Replace `/path/to/tool/chain/` with the actual path to your toolchain.
  Open the respective `xxx.code-workspace` file from that termianl or shell, compile, flash, and debug as usual.

## Next Steps
Add the below line in the proj.conf
   - CONFIG_NEWLIB_LIBC=y

Compile, flash, and debug as usual.