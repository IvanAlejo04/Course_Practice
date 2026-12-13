# Course_Practice
this is a repo where I will log my progress as I do the RTOS course

# Course Practice

Practice code written while following **"Build Your Own RealTime OS (RTOS)
From Ground Up on ARM 1"** by Israel Gbati (BHM Engineering Academy /
EmbeddedExpertIO) on Udemy.

https://www.udemy.com/course/rtos-building-from-ground-up-on-arm-processors/

## About
- Written on an STM32G4 board while working through the course.
- The drivers here follow the course's design. They are course exercises,
  not original designs.
- Anything marked "MY ADDITION" in the code or commits is something I
  added beyond the course.

## Structure
- `drivers/gpio/` - GPIO driver (LED output)
- `drivers/uart/` - UART driver (clock enable, alternate function, ...) (MY ADDITION)

# // Based on exercise from Israel Gbati's RTOS course (Udemy)
- `drivers/led.c/` - led driver
- `drivers/uart.c ` - uart driver
