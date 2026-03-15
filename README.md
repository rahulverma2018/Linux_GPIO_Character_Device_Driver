# Linux GPIO Character Device Driver (Raspberry Pi)

## Project Overview
This project demonstrates the development of a Linux Character Device Driver for Raspberry Pi using the Linux Kernel Module framework.

The driver creates a character device in the Linux kernel that allows communication between user-space applications and the kernel-space driver.

A simple user-space test application is provided to interact with the driver.

This project demonstrates fundamental concepts of Linux kernel driver development including:

- Kernel Module Programming
- Character Device Drivers
- User-space and Kernel-space communication
- Cross-compilation for ARM architecture
- Loading kernel modules on Raspberry Pi
- Device file creation in /dev

---

## Technologies Used

- C Programming
- Linux Kernel Modules
- Embedded Linux
- Raspberry Pi (ARM Architecture)
- QEMU (optional emulation)
- GCC Cross Compiler

---

## Project Structure

Linux_GPIO_Character_Device_Driver/
│
├── gpio_driver.c     # Linux kernel character device driver
├── test_gpio.c       # User-space test program
├── Makefile          # Kernel module build file
├── gpio_driver.ko    # Compiled kernel module
└── README.md

---

## How the Driver Works

1. The kernel module is inserted into the Linux kernel using `insmod`.
2. The driver registers a character device.
3. A device file is created in `/dev`.
4. A user-space application opens the device file.
5. Data is exchanged between user-space and kernel-space through read/write operations.
6. The driver prints messages to the kernel log (`dmesg`).

---

## Build the Driver

make

This generates the kernel module:    gpio_driver.ko

---

## Load the Driver

sudo insmod gpio_driver.ko

Check kernel messages:    dmesg | tail

---

## Check Device File

ls /dev

Expected device:    /dev/gpio_device

---

## Run the Test Program

Compile the user application:    gcc test_gpio.c -o test_gpio

Run the application:    sudo ./test_gpio

---

## Expected Output

User Application:

Opening device...
Writing to device...
Reading from device...
Closing device...


Kernel Log:

Device opened
Data written to device
Data read from device
Device closed

---

## Remove the Driver

sudo rmmod gpio_driver

Verify:    lsmod | grep gpio

---

## Key Learning Outcomes

This project demonstrates:

- Linux Character Device Driver development
- Kernel module loading and unloading
- Interaction between user-space and kernel-space
- Cross-compilation for ARM systems
- Embedded Linux driver testing on Raspberry Pi

---

## Author

Rahul Verma  
Electronics and Instrumentation Engineering  
NIT Nagaland