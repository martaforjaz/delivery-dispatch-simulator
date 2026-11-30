# Delivery Dispatch Simulator

I built this project for Algorithms and Data Structures at NOVA FCT. My goal was to simulate how a dispatcher tracks vehicles, pending orders, and elapsed time through a command-line interface. The recovered C program compiles on Linux and passed **3 of 3 output checks** in the example session.

## Run

```sh
make
./dispatch < examples/basic.txt
```

The bundled fixture adds a vehicle, removes it, registers another, advances the clock, and exits. Output is in Portuguese, following the original command interface.

## Verification

I made dictionary growth preserve the existing entries when allocation fails, fixed cleanup after a partial allocation, and used bulk copies when resizing. The [Linux workflow](https://github.com/martaforjaz/delivery-dispatch-simulator/actions/runs/46333955769) passed all three CLI checks after the changes.

![Example commands and CI verification](figures/example-and-metrics.svg)

The Linux workflow compiled the project and passed all three program-output checks in the example fixture. [Verification counts](figures/verification.json) and [vector PDF](figures/example-and-metrics.pdf). Figure follows [figures4papers](https://github.com/ChenLiu-1996/figures4papers) conventions.
