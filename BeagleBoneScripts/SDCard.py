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

def monitor_games(send_game, stop_event):
    prev_game = -1
    card_read = False

    while not stop_event.is_set():
        try:
            # No SD card
            if not os.path.exists(SD_Device):
                curr_game = 0
                card_read = False

            # New SD card
            elif not card_read:
                curr_game = detect_game()
                card_read = curr_game in (1, 2)

            # Same SD card
            else:
                curr_game = prev_game

            # Check for game change
            if curr_game != prev_game:
                print(f"New Game Detected: {curr_game}")
                send_game(curr_game)
                prev_game = curr_game

        except (OSError, ValueError, subprocess.CalledProcessError):
            card_read = False
            print("Read Error")

        time.sleep(0.25)