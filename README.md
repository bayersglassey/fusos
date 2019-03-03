
# FusOS

Implementation of the "fus" programming language which doesn't use the C standard library.

The goal is eventually to boot the computer directly into a fus REPL, and have it
function as an operating system.

The game plan:

    #include "includes.h"

    fus_vm_t vm;
    /* The fus_vm_t structure is many MB or GB in size (depending
    on the settings).
    You are expected to allocate one, then call fus_* functions on it.
    So bootloader largely just needs to figure out where to store the
    code and VM in RAM; no stdlib required.
    Simple REPL can be implemented using BIOS calls. */

