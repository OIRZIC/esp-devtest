"""Fail if a C library function in the ELF does not start with `entry`.

The Zephyr SDK's libc_nano.a has call0-ABI string functions; linking them into this
windowed-ABI program builds cleanly and then crashes. Usage: check_abi.py OBJDUMP ELF
"""
import re
import subprocess
import sys

listing = subprocess.run([sys.argv[1], "-d", sys.argv[2]],
                         check=True, capture_output=True, text=True).stdout
starts = re.findall(r"^[0-9a-f]+ <((?:mem|str)\w+)>:\n\S+\s+[0-9a-f]+\s+(\S+)", listing, re.M)
if not starts:
    sys.exit("check_abi: found no C library functions to check")
bad = [name for name, instruction in starts if instruction != "entry"]
if bad:
    sys.exit("check_abi: wrong calling convention: " + ", ".join(bad))
