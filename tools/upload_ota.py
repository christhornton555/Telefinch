"""Upload an already-built Telefinch application using the matching Arduino framework."""
import argparse
import getpass
import ipaddress
from pathlib import Path
import runpy
import sys

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("ip", help="Device IPv4 address from serial output")
args = parser.parse_args()
ip = ipaddress.IPv4Address(args.ip)
root = Path(__file__).resolve().parents[1]
firmware = root / ".pio" / "build" / "reterminal_e1001" / "firmware.bin"
uploader = Path.home() / ".platformio" / "packages" / "framework-arduinoespressif32" / "tools" / "espota.py"
if not firmware.is_file() or not uploader.is_file():
    parser.error("Build firmware first and check the installed Arduino framework path.")
password = getpass.getpass("OTA password: ")
if not password:
    parser.error("An OTA password is required.")
# Run in-process so the password is not a shell argument or in shell history.
sys.argv = [str(uploader), "-i", str(ip), "-p", "3232", "-P", "3233",
            "-a", password, "-f", str(firmware)]
runpy.run_path(str(uploader), run_name="__main__")
