/****************************************************************************
 * apps/examples/leds/led_main.c
 *
 * Licensed to the Apache Software Foundation (ASF) under one or more
 * contributor license agreements.  See the NOTICE file distributed with
 * this work for additional information regarding copyright ownership.  The
 * ASF licenses this file to you under the Apache License, Version 2.0 (the
 * "License"); you may not use this file except in compliance with the
 * License.  You may obtain a copy of the License at
 *
 *   http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.  See the
 * License for the specific language governing permissions and limitations
 * under the License.
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/ioctl.h>

#include <nuttx/leds/userled.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define USERLED_DEVNAME "/dev/userleds"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

int main(int argc, char *argv[])
{
  int fd;
  int ret;
  userled_set_t led_set = 0;
  int led = 0;

  printf("LED Example Application\n");

  /* Open the USERLED device */

  fd = open(USERLED_DEVNAME, O_WRONLY);
  if (fd < 0)
    {
      int errcode = errno;
      printf("ERROR: Failed to open %s: %d\n", USERLED_DEVNAME, errcode);
      return EXIT_FAILURE;
    }

  /* Turn on LED 0 */

  printf("Turning on LED %d\n", led);
  led_set = (1 << led);
  ret = ioctl(fd, ULEDIOC_SETALL, (unsigned long)led_set);
  if (ret < 0)
    {
      int errcode = errno;
      printf("ERROR: ioctl ULEDIOC_SETALL failed: %d\n", errcode);
      close(fd);
      return EXIT_FAILURE;
    }

  /* Wait a bit */

  sleep(2);

  /* Turn off all LEDs */

  printf("Turning off all LEDs\n");
  led_set = 0;
  ret = ioctl(fd, ULEDIOC_SETALL, (unsigned long)led_set);
  if (ret < 0)
    {
      int errcode = errno;
      printf("ERROR: ioctl ULEDIOC_SETALL failed: %d\n", errcode);
      close(fd);
      return EXIT_FAILURE;
    }

  /* Close the USERLED device */

  close(fd);
  printf("LED Example Application completed\n");

  return EXIT_SUCCESS;
}