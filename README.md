# Delivery Dispatch Simulator

A delivery dispatcher must track available vehicles, pending orders, and elapsed time. This NOVA FCT Algorithms and Data Structures project simulates those operations through a text command interface. The recovered final-phase source implements separate abstractions for the base, orders, vehicles, and collections.

## Run

```sh
make
./dispatch < examples/basic.txt
```

The bundled fixture adds a vehicle, removes it, registers another, advances the clock, and exits. Output is in Portuguese, following the original command interface.

## Verification

![Example commands and CI verification](figures/example-and-metrics.svg)

The Linux workflow compiled the project and passed all three program-output checks in the example fixture. [Verification counts](figures/verification.json) and [vector PDF](figures/example-and-metrics.pdf). Figure follows [figures4papers](https://github.com/ChenLiu-1996/figures4papers) conventions.
