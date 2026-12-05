import os
import subprocess
import time

SD_Device = "/dev/sda1"
Mount_Point = "/mnt/gamecard"

def detect_game():
    # Continue if SD card exists
    if not os.path.exists(SD_Device):
        return 0

    # Mount SD Card, read only, raise excep if fail
    subprocess.run(["sudo", "-n", "/bin/mount", "-o","ro,nosuid,nodev,noexec",SD_Device, Mount_Point], check=True)
    
    try:
        with open(Mount_Point + "/game.txt", "r") as file:
            game = int(file.read().strip()) # remove whitespace
    
    finally:
        # Unmount SD Card
        subprocess.run(["sudo", "-n", "/bin/umount", Mount_Point], check=True)
    
    # Success/fail
    return game if game in (1, 2) else 0

if __name__ == "__main__":
    prev_game = -1
    while True:
        try:
            current_game = detect_game()
            if current_game != prev_game:
                print(f"Game Detected: {current_game}")
                prev_game = current_game

        # For cmd fails and cartridge errors
        except (OSError, ValueError, subprocess.CalledProcessError):
            print("Read Error")

        time.sleep(1) # 1s
        
    
    