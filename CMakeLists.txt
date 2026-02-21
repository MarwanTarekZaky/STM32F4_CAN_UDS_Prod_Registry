
cmake_minimum_required(VERSION 3.16)
project(STM32F4_CAN_UDS_Prod_Registry C)
set(CMAKE_C_STANDARD 11)
add_library(core
  bsp/hal_port.c
  lib/ringbuf.c
  lib/crc32.c
  lib/tlv.c
  lib/mini_printf.c
  transport/isotp.c
  uds/uds_core.c
  uds/did_registry.c
  uds/routine_registry.c
  services/kv.c
  services/image.c
  services/dtc.c)
include_directories(bsp lib transport uds services)
add_executable(app app/main.c)
target_link_libraries(app core)

enable_testing()
add_executable(test_isotp tests/test_isotp.c transport/isotp.c lib/ringbuf.c)
add_executable(test_kv tests/test_kv.c services/kv.c lib/tlv.c bsp/hal_port.c)
add_executable(test_uds tests/test_uds.c transport/isotp.c uds/uds_core.c uds/did_registry.c uds/routine_registry.c lib/crc32.c lib/ringbuf.c bsp/hal_port.c services/kv.c lib/tlv.c services/image.c services/dtc.c)
include_directories(tests lib transport uds services bsp)
add_test(NAME isotp COMMAND test_isotp)
add_test(NAME kv COMMAND test_kv)
add_test(NAME uds COMMAND test_uds)
