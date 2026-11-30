# Storage safety policy

This branch adds a non-destructive validator for a proposed external storage target.

## Refusal rules

A target is refused if its path/model/capacity is unknown, if the user did not select it explicitly, if it is not identified as removable, if it is mounted, if it is the PS4 internal storage, or if the final confirmation path does not exactly match the selected path.

## Explicitly out of scope

This branch does not:
- scan or open block devices;
- mount or unmount filesystems;
- partition or format a disk;
- write an image;
- copy a root filesystem;
- modify the PS4 internal drive.

A future installer must add a read-only device discovery adapter, show exact device identity and capacity, verify the external target twice, then implement a separately tested write transaction with checksums, progress reporting, cancellation rules, and recovery guidance.
