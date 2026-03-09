import serial
import time

ser = serial.Serial("COM3",9600)

time.sleep(2)

def send_command(command):

    ser.write((command+"\n").encode())

    response = ser.readline().decode().strip()

    print("Arduino:",response)