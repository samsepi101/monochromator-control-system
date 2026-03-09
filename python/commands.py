from serial_control import send_command

def setWavelength(wavelength):

    send_command(f"SET {wavelength}")

def startScan():

    send_command("SCAN")

def stopScan():

    send_command("STOP")