# %%
import serial
import time
import pyvjoystick.vjoy as vjoy

SERIAL_PORT = "COM3"
KEY_MAPPINGS = {
    "1" : 1,
    "2" : 2,
    "3" : 3,
    "4" : 4,
    "5" : 5,
    "6" : 6,
    "7" : 7,
    "8" : 8,
}

current_key = None

dev = vjoy.VJoyDevice(1)
ser = serial.Serial(SERIAL_PORT, 9600)
time.sleep(2)


try:
    while ser.is_open:
        time.sleep(0.006)
        if ser.in_waiting > 0:
            signal = ser.readline().decode('utf-8').strip()
            #print(signal)
            if signal == "0":
                if current_key != None:
                    dev.set_button(current_key, 0)
                current_key = None
            else:
                current_key = signal if signal not in KEY_MAPPINGS else KEY_MAPPINGS[signal]
                dev.set_button(current_key, 1)

except:
    if current_key != None:
        dev.set_button(current_key, 0)
    ser.close()


