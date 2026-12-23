#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <x86/io.h>
// Ports
#define PS2_DATA_PORT 0x60
#define PS2_STATUS_PORT 0x64
#define PS2_COMMAND_PORT 0x64

// Status byte bit-masks
#define PS2_OUTPUT_STATUS 0x01
#define PS2_INPUT_STATUS  0x02
#define PS2_SYSTEM_FLAG   0x04
#define PS2_DATA          0x08
#define PS2_TIMEOUT       0x40
#define PS2_PARITY_ERROR  0x80

// Configuration byte bit-masks
#define PS2_FIRST_PORT_INT    0x1
#define PS2_SECOND_PORT_INT   0x2
#define PS2_FIRST_PORT_CLK  0x10
#define PS2_SECOND_PORT_CLK 0x20
#define PS2_FIRST_PORT_TRANS  0x40

// Commands
#define PS2_READ_BYTE           0x20  // +N for reading Nth byte
#define PS2_DISABLE_SECOND_PORT  0xA7
#define PS2_ENABLE_SECOND_PORT  0xA8
#define PS2_TEST_SECOND_PORT    0xA9
#define PS2_TEST_CTRL           0xAA
#define PS2_TEST_FIRST_PORT     0xAB
#define PS2_DISABLE_FIRST_PORT 0xAD
#define PS2_ENABLE_FIRST_PORT   0xAE
#define PS2_WRITE_BYTE          0x60
#define PS2_RESET               0xFF
#define PS2_CMD_SEND_TO_SECOND_DEVICE 0xD4

#define PS2_SELF_TEST_FAILED    0xFC

// Typedefs
typedef uint8_t ps2_stat_t;
typedef uint8_t ps2_cfg_t;

static inline ps2_stat_t ps2_read_status() {
  return inb(PS2_STATUS_PORT);
}

static inline uint8_t ps2_read_data() {
  while (!(ps2_read_status() & PS2_OUTPUT_STATUS));
  return inb(PS2_DATA_PORT);
}

static inline uint8_t ps2_read_data_int() {
  return inb(PS2_DATA_PORT);
}

static inline void ps2_send_data(uint8_t data) {
  while (ps2_read_status() & PS2_INPUT_STATUS);
  outb(PS2_DATA_PORT, data);
}

static inline void ps2_send_cmd(uint8_t cmd) {
  while (ps2_read_status() & PS2_INPUT_STATUS);
  outb(PS2_COMMAND_PORT, cmd);
}

static inline ps2_cfg_t ps2_read_cfg() {
  ps2_send_cmd(PS2_READ_BYTE);
  return ps2_read_data_int();
}

static inline void ps2_write_cfg(ps2_cfg_t cfg) {
  ps2_send_cmd(PS2_WRITE_BYTE);
  ps2_send_data(cfg);
}

static inline bool ps2_read_data_to(uint8_t* buf, int timeout) {
  while (timeout-- > 0) {
    if (ps2_read_status() & PS2_OUTPUT_STATUS) {
      *buf = inb(PS2_DATA_PORT);
      return true;
    }
  }
  return false;
}
