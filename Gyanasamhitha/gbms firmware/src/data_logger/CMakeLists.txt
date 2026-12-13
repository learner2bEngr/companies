FILE(GLOB datalogger_srcs *.c)
target_sources(app PRIVATE ${datalogger_srcs})