# Only runs on the Beagle, but added here for visual
import socket
import pickle
import struct
import serial
import cv2
import argparse
import numpy as np
import threading
from SDCard import monitor_games

from struct import *

def face_detect(image, faceCascade):
    if len(image.shape)==3:
        gray = cv2.cvtColor(image, cv2.COLOR_BGR2GRAY)
    else:
        gray = image

    # Detect faces in the image
    faces = faceCascade.detectMultiScale(
        gray,
        scaleFactor=1.1,
        minNeighbors=5,
        minSize=(30, 30),
        flags=cv2.CASCADE_SCALE_IMAGE
    )
    return faces

def draw_face_boxes(image, faces):
    if faces is None:
        return image
    for (x, y, w, h) in faces:
        cv2.rectangle(image, (x, y), (x+w, y+h), (0, 255, 0), 2)
    return image



if __name__ == "__main__":
    # Specify IP Host and Port
    HOST = "192.168.7.1"  # Replace with our server's IP address
    PORT = 12345          # Same port as the server

    # Connect to socket
    client_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    parser = argparse.ArgumentParser()
    parser.add_argument("--casc_Path", type=str, default="haarcascade_frontalface_default.xml")
    args = parser.parse_args()
    cascPath = args.casc_Path

    faceCascade = cv2.CascadeClassifier(cascPath)

    # Configure UART
    UARTConfig = serial.Serial(
        port="/dev/ttyS4",
        baudrate=115200,
        bytesize=serial.EIGHTBITS,
        parity=serial.PARITY_NONE,
        stopbits=serial.STOPBITS_ONE,
        timeout=1
    )
    
    uart_mutex = threading.Lock() # cartridge shares with camera
    stop_event = threading.Event()

    # checks for mutex
    def send_uart(command):
        with uart_mutex:
            UARTConfig.write(bytes([command]))
            
    sd_thread = None

    try:
        # Connect to the server
        client_socket.connect((HOST, PORT))
        print("Connected to server at {}:{}".format(HOST, PORT))
        FRAME_BYTES = 76809
        
        # SD Card Thread
        sd_thread = threading.Thread(target=monitor_games, args=(send_uart, stop_event))
        sd_thread.start()

        # Handling data
        face_unlocked = False
        while True:
            # Receive data from Server
            data = b""
            while(len(data) < FRAME_BYTES):
                packet = client_socket.recv(FRAME_BYTES - len(data))

                if not packet:
                    print("Disconnected")
                    break

                data = data + packet

            if(len(data) != FRAME_BYTES):
                break

            # Rebuild received frame
            gray_frame = np.frombuffer(pickle.loads(data), dtype=np.uint8).reshape((240, 320))

            # Detect faces, calculate coordinates
            downscaled_frame = cv2.resize(gray_frame, (160, 120))
            faces = face_detect(downscaled_frame, faceCascade)
            print("Frame received successfully!")
            print("Faces detected:", len(faces))
            if len(faces) > 0 and not face_unlocked:
                send_uart(4)
                face_unlocked = True

            # Send how many faces
            client_socket.sendall(struct.pack("<H", len(faces)))

            # Send coordinates
            for (x,y,w,h) in faces:
                # Rescaling
                x,y,w,h = int(x)*4, int(y)*4, int(w)*4, int(h)*4;

                print(f"Face coordinates: {x}, {y}, {w}, {h}")

                # Send coordinates to server, also ACK
                client_socket.sendall(struct.pack("<4H", int(x)//2, int(y)//2, int(w)//2, int(h)//2))



    except Exception as e:
        print("Error: {}".format(e))
    finally:
        # Stop sd card
        stop_event.set()
        if sd_thread is not None and sd_thread.is_alive():
            sd_thread.join()        
        
        # Close the client socket
        client_socket.close()
        UARTConfig.close()