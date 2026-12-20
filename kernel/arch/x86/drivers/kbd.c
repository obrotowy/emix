#include <x86/ps2.h>
#include <kio.h>
#include <panic.h>
#include <stdbool.h>

#define PS2_POLL_TIMEOUT 64

void kbd_init() {
  // Assuming the PS2 controller exists, which is not correct for some platforms
  
  // Disable devices
  ps2_send_cmd(PS2_DISABLE_FIRST_PORT);
  ps2_send_cmd(PS2_DISABLE_SECOND_PORT);

  // Flush buffer
  while (ps2_read_status() & PS2_OUTPUT_STATUS)
    ps2_read_data();

  // Set configuration byte
  ps2_cfg_t cfg = ps2_read_cfg();
  cfg &= ~(PS2_FIRST_PORT_INT | PS2_FIRST_PORT_INT | PS2_FIRST_PORT_TRANS);
  ps2_write_cfg(cfg);

  // Controler self-test
  ps2_send_cmd(PS2_TEST_CTRL);
  uint8_t response = ps2_read_data();
  if (response != 0x55) {
    kprintf("PS/2 Self-test response: 0x%X\n", response);
    panic("PS/2 controler self-test failed failed");
  }

  // Dual channel check
  ps2_send_cmd(PS2_ENABLE_SECOND_PORT);
  bool dual = (ps2_read_cfg() & PS2_SECOND_PORT_CLK);

#ifdef DEBUG
  kprintf("[ps2] %s-channel controller detected.\n", dual ? "dual" : "single");
#endif

  if (dual) {
    ps2_send_cmd(PS2_DISABLE_SECOND_PORT);
    cfg = ps2_read_cfg();
    cfg &= ~(PS2_SECOND_PORT_INT | PS2_SECOND_PORT_CLK);
  }

  // Test ports
  ps2_send_cmd(PS2_TEST_FIRST_PORT);
  response = ps2_read_data();
#ifdef DEBUG
  kprintf("[ps2] First port test %s.\n", (response == 0) ? "succeded" : "failed");
#endif
  if (dual) {
    response = ps2_read_data();
#ifdef DEBUG
    kprintf("[ps2] Second port test %s.\n", (response == 0) ? "succeded" : "failed");
#endif
  }

  // Enable devices
  ps2_send_cmd(PS2_ENABLE_FIRST_PORT);
  cfg = ps2_read_cfg();
  if (dual) {
    ps2_send_cmd(PS2_ENABLE_SECOND_PORT);
  }
  ps2_write_cfg(cfg);

  // Reset devices
  for (int dev_id = 0; dev_id < (dual ? 2 : 1); ++dev_id) {
#ifdef DEBUG
    kprintf("[ps2] Reseting device %d\n", dev_id);
#endif
    if (dev_id == 1)
      ps2_send_cmd(PS2_CMD_SEND_TO_SECOND_DEVICE);
    ps2_send_data(PS2_RESET);
    uint8_t buf[4];
    int i = 0;
    for (; i<4; ++i) {
      if (!ps2_read_data_to(&buf[i], PS2_POLL_TIMEOUT))
        break;
    }
    if (i == 0 || buf[0] == PS2_SELF_TEST_FAILED) {
      kprintf("[ps2] Device %d self-test failed.", dev_id);
      panic("PS/2 Initialization failed.");
    } 
#ifdef DEBUG
    else {
      kprintf("[ps2] Device %d response: ", dev_id);
      for (int x = 0; x < i; ++x)
        kprintf("%X", buf[x]);
      kputc('\n');
    }
#endif
  }
  // Enable interrupts
  cfg = ps2_read_cfg();
  cfg |= PS2_FIRST_PORT_INT;
  if (dual) {
    ps2_send_cmd(PS2_ENABLE_SECOND_PORT);
    cfg |= PS2_SECOND_PORT_INT;
  }
  ps2_write_cfg(cfg);
}

void kbd_handler() {
  uint8_t c = ps2_read_data();
#ifdef DEBUG
  kprintf("[ps2] kb press: 0x%X\n", c);
#endif
}