#include "tusb.h"

static volatile bool is_mounted = false;

void tud_mount_cb(void) 
{
  is_mounted = true;
}

void tud_umount_cb(void) 
{
  is_mounted = false;
}

void app_usb_poll(void) 
{
  tud_task();
  if (tud_ready() && tud_cdc_connected()) 
  {
    cdc_task();// Safe to send CDC traffic
  }
}
