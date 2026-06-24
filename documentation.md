# SYSTEM-X ABI

## System-X grants power to the code and with high effeciency and relliability for a multitude of devices

System-X uses RAX to store the instruction you want to call.

CALL [RBX + 8] -- To access the System-X ABI

| RAX  | SYSCALL          |
|------|------------------|
| 0x01 | SYS_EXIT         |
| 0x02 | SYS_YIELD        |
| 0x03 | SYS_SPAWN        |
| 0x04 | SYSCALL          |
| 0x05 | SYS_OS_CHECK     |
| 0x06 | SYS_ARCH_CHECK   |
| 0x10 | SYS_ALLOC        |
| 0x11 | SYS_FREE         |
| 0x12 | SYS_MEM_COPY     |
| 0x13 | SYS_MEM_SET      |
| 0x14 | SYS_TIMER        |
| 0x15 | SYS_DELAY        |
| 0x20 | SYS_CLI_WRITE    |
| 0x21 | SYS_CLI_READ     |