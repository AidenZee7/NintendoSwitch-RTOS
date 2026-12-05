import socket
import pickle
import struct
import cv2
from time import sleep

if __name__ == "__main__":
    # Specify IP Host and Port
    HOST = "0.0.0.0"  # Listen on all interfaces
    PORT = 12345      # Port to listen on

    # Create socket
    server_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

    # Bind port and begin listening for a connection
    server_socket.bind((HOST, PORT))
    server_socket.listen(1)
    print(f"Server listening on {HOST}:{PORT}...")

    try:
        # Accept connection from a client
        conn, addr = server_socket.accept()
        print(f"Connection established with {addr}")

        video_capture = cv2.VideoCapture(0)
        
        # Continuously receive data from the client
        while True:
            # Checks if camera has been opened correctly
            if video_capture.isOpened() == False:
                print("Unable to load camera")
                sleep(5)
            else:
                # Read frame
                ret, frame = video_capture.read()
                if ret == False:
                    print("Can't read")
                    break
                
                
                # Downsampling
                frame_resized = cv2.resize(frame, (320, 240))
                
                # Grayscale
                gray_frame = cv2.cvtColor(frame_resized, cv2.COLOR_BGR2GRAY)
                print("Raw frame size:", gray_frame.nbytes, "bytes");
                
                # Send to client
                packaged_data = pickle.dumps(gray_frame.tobytes())
                conn.sendall(packaged_data)
                print(f"Sent {len(packaged_data)} bytes")
                
                # [Check for client coordinates]
                # Receive number of faces detected
                face_count = b""
                while(len(face_count) < 2):
                    packet = conn.recv(2 - len(face_count))
                    face_count = face_count + packet             
                
                # Unpack from little endian to readable, always returns a tuple
                num_faces = struct.unpack("<H", face_count)[0]
                
                
                # Receive coordinates
                for i in range(num_faces):
                    cc = b""
                    
                    # Grab all of client coordinates
                    while(len(cc) < 8):
                        packet = conn.recv(8 - len(cc))
                        cc = cc + packet
                    
                    # Unpack data
                    x,y,w,h = struct.unpack("<4H", cc)
                    
                    # Draw bounding box
                    cv2.rectangle(frame_resized, (x, y), (x+w, y+h), (0, 255, 0), 2)
                    cv2.putText(frame_resized, "Scanning Face", (x, max(15, y-10)), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0), 1)
                    
                # Display
                cv2.imshow('Nintendo Switch RTOS - Camera', frame_resized)
                
                # Press q to exit
                if cv2.waitKey(1) & 0xFF == ord('q'):
                    break
                   
            
    except Exception as e:
        print(f"Error: {e}")
    finally:
        # Close the server
        conn.close()
        server_socket.close()
        print("Connection closed.")
        

        video_capture.release()
        cv2.destroyAllWindows()