# Cross-compile & Embedded integration

Build for host:
cd src && make

Cross-compile (placeholder):
export TOOLCHAIN=$[TOOLCHAIN]
# Example: export TOOLCHAIN=aarch64-linux-gnu-
make CROSS_COMPILE=$TOOLCHAIN

QEMU:
- Use a Linux image with required libs.
- TODO: provide a ready QEMU image.

Board notes:
- Target STM32MP1/Yocto: adapt kernel network settings, enable real-time preemption.
- TODO: provide Yocto recipe / Buildroot fragment.
