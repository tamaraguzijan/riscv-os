# RISC-V Operating System

A small operating system kernel written from scratch in C++ and RISC-V Assembly, running on the QEMU emulator.

## Features
- Memory allocator
- Threads (process control blocks) with context switching
- FIFO scheduler with time slicing
- Semaphores
- Timed thread sleep
- Interrupt-driven console I/O with a buffer
- System calls with user/kernel mode separation (trap handler)
- C and C++ APIs (`Thread`, `Semaphore` classes)

## Technologies
C++, RISC-V Assembly, QEMU, GDB

## Project structure
- `h/` - header files
- `src/` - kernel source code (trap handler, memory allocator, PCB, scheduler, semaphores, console, syscalls)

## Note
This project was developed as part of the Operating Systems course at the School of Electrical Engineering, University of Belgrade. The course framework (`lib/`) is not included in this repository.

## Author
Tamara Guzijan
