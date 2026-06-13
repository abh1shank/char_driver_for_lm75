# Linux Virtual Sensor Character Driver

A custom Linux kernel module implementing a bi-directional virtual character device (`/dev/CHAR_DEV`). This project serves as a foundational exploration of the Linux Kernel Module (LKM) API, specifically focusing on safe memory isolation, concurrency control, and dynamic hardware abstraction.

## Key Features & Concepts Demonstrated

* **Kernel/User Space Isolation:** Implements secure data passing across the syscall boundary using `copy_to_user` and `copy_from_user` to prevent unauthorized memory access or kernel panics.
* **Concurrency Control:** Utilizes kernel Mutex locking (`struct mutex`) to prevent race conditions during simultaneous read/write operations from multiple user-space processes.
* **Dynamic Device Registration:** Leverages `alloc_chrdev_region` and `cdev_add` for dynamic major/minor number allocation, avoiding static conflicts.
* **Sysfs Device Classing:** Uses `class_create` and `device_create` to automatically generate the device node in `/dev` upon module load.
* **File Operations API:** Custom implementation of the `file_operations` struct (`open`, `read`, `write`, `release`).

## Prerequisites

Ensure you have the build essentials and Linux headers installed for your system (tested on Debian/Pop!_OS environments):

```bash
sudo apt update
sudo apt install build-essential linux-headers-$(uname -r)
