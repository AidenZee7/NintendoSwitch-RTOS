

# Game Cartridge Logic

The BeagleBone Black runs Linux on a microSD and contains a USB port. The game cartridge is simply another microSD that contains a text file for the game that can be plugged into that USB through an adapter. I created a directory in the BeagleBone so I could use it as a mount point and mounted the microSD card's file system to the directory (read-only).
