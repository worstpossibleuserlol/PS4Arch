# Model identification

This branch adds a conservative model-family lookup for the manager core.

- CUH-10xx / CUH-11xx are mapped to Aeolia based on the reviewed community documentation.
- Other families remain unknown until the exact board/southbridge mapping is backed by evidence.
- The lookup is not a hardware probe and must never overwrite a real southbridge identifier returned by a platform adapter.
- A family mapping does not imply that a kernel, initramfs, loader, or firmware combination is compatible.

For CUH-1000A, the lookup reports the Aeolia family but the compatibility engine continues to report Linux boot support as untested for firmware 14.00.
