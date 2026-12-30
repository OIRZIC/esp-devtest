"""Print the ESP32's serial output. Usage: monitor.py PORT [--reset] [--seconds N]"""
import argparse
import sys
import time

import serial

parser = argparse.ArgumentParser()
parser.add_argument("port")
parser.add_argument("--reset", action="store_true", help="reset the chip first")
parser.add_argument("--seconds", type=float, help="stop after this long")
args = parser.parse_args()

# DTR and RTS drive GPIO0 and EN: set both inactive before opening, so that
# opening the port does not reset the chip.
port = serial.Serial()
port.port = args.port
port.baudrate = 115200
port.timeout = 0.1
port.dtr = False
port.rts = False
port.open()

if args.reset:
    port.rts = True
    time.sleep(0.1)
    port.rts = False

end = time.monotonic() + args.seconds if args.seconds else None
try:
    while end is None or time.monotonic() < end:
        sys.stdout.write(port.read(256).decode("ascii", "replace"))
        sys.stdout.flush()
except KeyboardInterrupt:
    pass
finally:
    port.close()
