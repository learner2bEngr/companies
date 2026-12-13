# Sample Logging Application

This repository contains our BMS application. The main purpose of this
application is to serve as a reference on how to logging Zephyr-based
applications using abstract layers. 

### Initialization

The first step is to initialize the workspace folder (``gbms_workspace``) where
the ``gbms_firmware`` and all Zephyr modules will be cloned. Run the following
command:

```shell
# initialize my-workspace for the example-application (main branch)
west init -m ssh://<username>@source.gytechs.com:29418/gytechs/gbms_firmware --mr master gbms_workspace
<username> is a placeholder ,repecstive user should replace with their username
# update Zephyr modules
cd gbms_workspace
west update
```

### Building and running

To build the sample logging application, run the following commands:

```shell
cd gbms_workspace/samples/logging
west build -b g_bms app -p always
```

Once you have built the application, run the following command to flash it:

```shell
west flash
```