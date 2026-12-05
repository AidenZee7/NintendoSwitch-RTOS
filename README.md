

# Game Cartridge Logic

The BeagleBone Black runs Linux on a microSD and contains a USB port. The game cartridge is simply another microSD that contains a text file for the game that can be plugged into that USB through an adapter. I created a directory in the BeagleBone so I could use it as a mount point and mounted the microSD card's file system to the directory (read-only). This needs to be done in order to access the files since the BeagleBone doesn't attach files to a directory automatically.

A problem I ran into was the sudo commands needed to to mount/unmount the SD card. After a while, it requires a sudo password. To solve this, I created a custom configuration file to grant the program to use the specific mount/unmount commands without a sudo password.
